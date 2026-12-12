#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include "foominer_mp.h"

int main( int argc, char* argv[])
{
  int difficulty, nminers, status;
  char * blockfile;
  uint32_t nonce_start = FOOMINER_NONCE_START, nonce_end=FOOMINER_NONCE_END;
  pid_t pid;

  if( argc < 4){
    printf("Too few arguments.\nUsage:\n");
    printf("%s <block file> <difficulty> <num miners>\n", argv[0]);
    return -1;
  }

  blockfile = argv[1];
  difficulty = atoi( argv[2]);
  nminers = atoi( argv[3]);

  struct foominer_data miner[nminers];

  foominer_distribute_workload( nonce_start, nonce_end, miner, nminers);

  for( int i = 0; i < nminers; i++){
    /* 1: Create miner processes and use foominer_exec() */
    pid = fork();
    if( pid < 0){
      perror("fork");
      foominer_miner_kill_remaining( miner, nminers);
      return -1;
    }
    if( pid == 0){
      if( foominer_exec( blockfile, difficulty, &miner[i]) == -1){
        perror("foominer_exec");
        _exit(EXIT_FAILURE);
      }
    }
    miner[i].pid = pid;
  }

  int minersrunning = nminers;

  while( minersrunning > 0){

    /* 2: Wait for a miner process to end */
    pid = wait(&status);
    if( pid < 0){
      if( errno == EINTR)
        continue;
      perror("wait");
      return -1;
    }

    minersrunning--;
    int miner_index = foominer_miner_ended( pid, miner, nminers);

    if( WIFEXITED( status)){
      switch(WEXITSTATUS(status)){
        case -1:
          printf("Miner %d (PID=%d) reports error status. Terminating others and exiting.\n", miner_index, pid);
          foominer_miner_kill_remaining( miner, nminers);
          return -1;
        case 0:
          printf("Miner %d (PID=%d) reports nonce found. Terminating other miners.\n", miner_index, pid);
          foominer_miner_kill_remaining( miner, nminers);
          return 1;
        case 1:
          printf("Miner %d (%d) reports no solution found.\n", miner_index, pid);
          break;
      }
    } 
    else {
      printf("Miner %d (%d) crashed. Terminating others and exiting.\n", miner_index, pid);
      foominer_miner_kill_remaining( miner, nminers);
      return -1;
    }
  }
  printf("All miners ended and no solution found.\n");
  return 0;
}

int foominer_exec( char * blockfile, int difficulty, struct foominer_data * miner){

    /* 4: execute miner using execve(). Return -1 in case of error */
    char diff_str[16];
    char start_str[16];
    char end_str[16];

    sprintf(diff_str, "%d", difficulty);
    sprintf(start_str, "%u", miner->nonce_start);
    sprintf(end_str, "%u", miner->nonce_end);

    char *args[] = {
      FOOMINER_MINER_PROG,
      blockfile,
      diff_str,
      start_str,
      end_str,
      NULL
    };

    char *envp[] = { NULL };

    execve(FOOMINER_MINER_PROG, args, envp);
    return -1;
}

void foominer_distribute_workload( uint32_t nonce_start, uint32_t nonce_end, struct foominer_data * miner, int nminers){

  uint32_t workload;

  for( int i = 0; i < nminers; i++){
    miner[i].nonce_start = nonce_start;
    workload = (nonce_end-nonce_start)/(nminers-i);
    miner[i].nonce_end = nonce_start + workload;
    nonce_start+=workload;
  }
} 

int foominer_miner_ended( int pid, struct foominer_data * miner, int nminers){
  for( int i = 0; i < nminers; i++)
    if( miner[i].pid == pid){
      miner[i].pid = 0;
      return i;
    }
  return -1;
}

void foominer_miner_kill_remaining( struct foominer_data * miner, int nminers){
        /* 3: Terminate all remaining active miner processes */
        for( int i = 0; i < nminers; i++){
          if( miner[i].pid > 0){
            kill(miner[i].pid, SIGTERM);
          }
        }
}

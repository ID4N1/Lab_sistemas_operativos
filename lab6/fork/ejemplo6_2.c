#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main( int argc, char* argv[]){
	pid_t pid = fork();
	int s,retval;
	char * myargv[] = { "ejemplo6_2b", "Uno", "Dos", "Tres", "Catorce!", NULL};
	char * myenv[] = { NULL};

	if(pid != 0){
		printf("Me. (PID: %d)\n", getpid() );
		wait(&s);
		if(WIFEXITED(s)){
			retval = WEXITSTATUS(s);
			printf("Salida=(%d)", retval);
		}
	}
	if(pid == 0){
		if( execve( myargv[ 0], myargv, myenv) == -1){
			perror( "Error lanzando el programa de ejemplo.");
		exit( -1);
		}
	}
	return 0;
}


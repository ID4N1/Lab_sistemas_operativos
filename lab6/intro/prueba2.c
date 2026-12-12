#include<stdio.h>
#include<errno.h>
#include<fcntl.h>

int fd; 

int main( int argc, char* argv[]){

  if( argc < 2){ 
    printf("Missing argument.\n");
    printf("Usage: %s <filename>\n", argv[0]);
    return -1;
  }

  fd = open( argv[1], 2);
  if(fd == -1) { /* If there's an error opening the file */
    perror("Error al abrir");
    return -1;
  }
  printf("File opened successfully.\n");
  return 0;
}


#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
int main( int argc, char* argv[]){
pid_t pid = fork();
    if( pid != 0){ 
        printf("Padre: esperando a que finalice el proceso hijo...\n");
	wait(NULL);
        printf("Padre: hijo (%d) finalizado.\n", pid);
    } else {
        printf("Hijo: durmiendo unos segundos...\n");
        sleep( 1); 
        printf("Hijo: finalizando.\n");
    }   
    return 0;
}


#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <sys/syscall.h>
int main( int argc, char* argv[]){
pid_t pid = fork();
int s,retval;
    if( pid != 0){ 
        printf("Padre: esperando a que finalice el proceso hijo...\n");
	wait(&s);
	if(WIFEXITED(s)){
		retval = WEXITSTATUS(s);
		printf("Padre: hijo (PID=%d) finalizado con estado de salida %d.\n", pid, retval);
	}
    } else {
        printf("Hijo: durmiendo unos segundos...\n");
        sleep( 1); 
        printf("Hijo: finalizando.\n");
	exit(1);
    }   
    return 0;
}


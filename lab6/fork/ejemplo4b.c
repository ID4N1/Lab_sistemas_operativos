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
		if(retval != (0)){
		printf("Padre: hijo (PID=%d) finalizado con estado de salida %d.\n", pid, retval);
		}else{
			printf("Padre: hijo finalizado anormalmente con codigo (%d).\n", retval);
		}
	}
    } else {
        printf("Hijo: durmiendo unos segundos...\n");
        sleep( 1);  
	srand( getpid()); /* Initialize pseudorandom number generator */
        int d = rand() % 3; /* Asigna a d un n. aleatorio entre 0 y 2) */
        if(d==0){
		exit(0);
	}else{
		printf("Hijo: calculando 100/%d = %d y finalizando.\n", d, 100/d);
	}
	exit(1);
    }   
    return 0;
}


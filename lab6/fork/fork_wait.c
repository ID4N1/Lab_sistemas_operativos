#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
int main(int argc, char *argv[]) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        printf("Soy (%d), mi padre es (%d).\n", getpid(), getppid());
    } else {
        printf("Soy (%d), mi hijo es (%d).\n", getpid(), pid);
    }
	wait(NULL);
    return 0;
}

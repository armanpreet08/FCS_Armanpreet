#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    pid_t child_pid;
    int exit_status = 0;

    printf("[Parent] Initialized | PID = %d\n", getpid());

    child_pid = fork();

    if (child_pid < 0) {
        perror("Error creating child process");
        return EXIT_FAILURE;
    }

    if (child_pid == 0) {
        printf("[Child]  Active      | PID = %d | PPID = %d\n", getpid(), getppid());
        printf("[Child]  Replacing process image with 'date' via execlp()...\n");
        execlp("date", "date", NULL);
        perror("execlp failed");
        exit(EXIT_FAILURE);
    } else {
        printf("[Parent] Waiting for child PID %d to complete...\n", child_pid);
        waitpid(child_pid, &exit_status, 0);
        if (WIFEXITED(exit_status)) {
            printf("[Parent] Child terminated cleanly (exit code = %d).\n", WEXITSTATUS(exit_status));
        }
        printf("[Parent] Finished execution | PID = %d\n", getpid());
    }

    return EXIT_SUCCESS;
}

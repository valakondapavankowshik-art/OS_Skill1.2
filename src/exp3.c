#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } else if (pid == 0) {
        // Child process execution
        printf("[Child Process] PID: %d, Parent PID: %d\n", getpid(), getppid());
        printf("[Child Process] Simulating task (sleeping for 2 seconds)...\n");
        sleep(2);
        printf("[Child Process] Task complete. Exiting with code 42.\n");
        exit(42);
    } else {
        // Parent process waiting for child
        int status;
        printf("[Parent Process] PID: %d waiting for child process (PID: %d)...\n", getpid(), pid);
        
        pid_t child_pid = wait(&status);

        if (WIFEXITED(status)) {
            printf("[Parent Process] Child (PID: %d) terminated normally with exit status: %d\n", 
                   child_pid, WEXITSTATUS(status));
        }
    }

    return 0;
}

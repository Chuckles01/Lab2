#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

#define NUM_CHILDREN 15

int main() {
    pid_t childPids[NUM_CHILDREN];
    int status;

    printf("Parent PID: %d\n\n", getpid());

    // Each row is a command (program name + up to 1 argument + NULL)
    char *commands[NUM_CHILDREN][3] = {
        {"ls", NULL, NULL},
        {"date", NULL, NULL},
        {"whoami", NULL, NULL},
        {"pwd", NULL, NULL},
        {"echo", "Hello Charles Link", NULL}, // required "Hello <Your Name>"
        {"uname", "-a", NULL},
        {"id", NULL, NULL},
        {"ps", NULL, NULL},
        {"invalid_cmd1", NULL, NULL},   // invalid -> execvp fail
        {"invalid_cmd2", NULL, NULL},   // invalid -> execvp fail
        {"sleep", "1", NULL},
        {"sleep", "2", NULL},
        {"sleep", "3", NULL},
        {"sleep", "4", NULL},           // will be replaced by abort below
        {"sleep", "5", NULL}            // will be replaced by abort below
    };

    // 1) Create children, store PIDs in creation order
    for (int i = 0; i < NUM_CHILDREN; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork failed");
            exit(1);
        }

        if (pid == 0) { // child
            printf("Child %d | PID %d | Command: %s\n",
                   i, getpid(), commands[i][0]);

            // 2) Intentionally terminate abnormally for 2 children
            if (i == 13 || i == 14) {
                abort(); // terminates by signal
            }

            // 3) Run the command using execvp
            execvp(commands[i][0], commands[i]);

            // execvp only returns if it FAILS
            perror("execvp failed");
            exit(127);
        }

        // parent stores PID
        childPids[i] = pid;
    }

    // 4) Parent waits in creation order
    int normal0 = 0, normalNon0 = 0, signaled = 0;

    printf("\n--- Waiting for children (creation order) ---\n\n");

    for (int i = 0; i < NUM_CHILDREN; i++) {
        if (waitpid(childPids[i], &status, 0) < 0) {
            perror("waitpid failed");
            exit(1);
        }

        if (WIFEXITED(status)) {
            int code = WEXITSTATUS(status);
            printf("Child %d exited normally with code %d\n", i, code);
            (code == 0) ? normal0++ : normalNon0++;
        } else if (WIFSIGNALED(status)) {
            int sig = WTERMSIG(status);
            printf("Child %d terminated by signal %d\n", i, sig);
            signaled++;
        }
    }

    // 5) Summary
    printf("\n--- Summary ---\n");
    printf("Normal exit (0): %d\n", normal0);
    printf("Normal exit (non-zero): %d\n", normalNon0);
    printf("Terminated by signal: %d\n", signaled);

    return 0;
}

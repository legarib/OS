#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int i;
    int n = argc - 1;

    printf("\n[Child] Array received from parent: ");
    for (i = 1; i < argc; i++) {
        printf("%s ", argv[i]);
    }

    printf("\n[Child] Array in reverse order: ");
    for (i = n; i >= 1; i--) {
        printf("%s ", argv[i]);
    }
    printf("\n");

    printf("[Child] PID: %d | Parent PID: %d\n", getpid(), getppid());
    return 0;
}


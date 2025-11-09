#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Simple Bubble Sort
void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    int n, i;
    pid_t pid;

    printf("Enter size of array: ");
    scanf("%d", &n);

    int arr[n];
    printf("Enter %d elements: ", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    // Sort array in parent process
    bubbleSort(arr, n);

    printf("\n[Parent] Sorted array: ");
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if (pid == 0) {
        // ----- Child Process -----
        printf("[Child] Executing reverse_display using execve()...\n");

        // Prepare arguments for execve
        char *args[n + 2];
        args[0] = "./reverse_display";

        // Convert integers to strings
        static char values[20][20];
        for (i = 0; i < n; i++) {
            sprintf(values[i], "%d", arr[i]);
            args[i + 1] = values[i];
        }
        args[n + 1] = NULL;

        execve(args[0], args, NULL);
        perror("execve failed");
        exit(1);
    } else {
        wait(NULL); // Optional, wait for child
        printf("[Parent] Child completed execution.\n");
    }

    return 0;
}


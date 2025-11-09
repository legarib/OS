#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

void merge(int[], int, int, int);
void part(int[], int, int);

int main() {
    int x[10], size, i;
    pid_t pid;

    printf("\nEnter size of the array: ");
    scanf("%d", &size);

    printf("Enter %d elements: ", size);
    for (i = 0; i < size; i++)
        scanf("%d", &x[i]);

    pid = fork();  // Create a child process

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } 
    else if (pid == 0) {
        // ----- Child Process -----
        printf("\n[Child] PID: %d | Parent PID: %d\n", getpid(), getppid());

        // Convert integer array into string arguments for execve
        char *args[size + 2];
        args[0] = "./child_sort"; // Child executable name

        static char vals[10][10];
        for (i = 0; i < size; i++) {
            sprintf(vals[i], "%d", x[i]);
            args[i + 1] = vals[i];
        }
        args[size + 1] = NULL;

        execve(args[0], args, NULL); // Replace process with child_sort
        perror("execve failed");
        exit(1);
    } 
    else {
        // ----- Parent Process -----
        printf("\n[Parent] Waiting for child to finish...\n");
        wait(NULL); // Wait for child
        printf("[Parent] Child completed.\n");

        // Parent performs merge sort
        part(x, 0, size - 1);

        printf("\n[Parent] PID: %d\n", getpid());
        printf("[Parent] Merge sorted elements: ");
        for (i = 0; i < size; i++)
            printf("%d ", x[i]);
        printf("\n\n");
    }

    return 0;
}

// Merge Sort Functions
void merge(int arr[], int min, int mid, int max) {
    int tmp[30];
    int i, j, k, m;
    j = min;
    m = mid + 1;
    for (i = min; j <= mid && m <= max; i++) {
        if (arr[j] <= arr[m])
            tmp[i] = arr[j++];
        else
            tmp[i] = arr[m++];
    }
    if (j > mid)
        for (k = m; k <= max; k++)
            tmp[i++] = arr[k];
    else
        for (k = j; k <= mid; k++)
            tmp[i++] = arr[k];
    for (k = min; k <= max; k++)
        arr[k] = tmp[k];
}

void part(int arr[], int min, int max) {
    int mid;
    if (min < max) {
        mid = (min + max) / 2;
        part(arr, min, mid);
        part(arr, mid + 1, max);
        merge(arr, min, mid, max);
    }
}


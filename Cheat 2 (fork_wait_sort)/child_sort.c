#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void quicksort(int[], int, int);

int main(int argc, char *argv[]) {
    int i, x[10], size = argc - 1;

    for (i = 0; i < size; i++)
        x[i] = atoi(argv[i + 1]);

    printf("\n[Child] Performing Quick Sort...\n");
    quicksort(x, 0, size - 1);

    printf("[Child] Quick sorted elements: ");
    for (i = 0; i < size; i++)
        printf("%d ", x[i]);
    printf("\n");

    printf("[Child] PID: %d | Parent PID: %d\n", getpid(), getppid());
    printf("[Child] Sleeping for 10s to become orphan...\n");
    sleep(10);

    printf("[Child] Now new parent is: %d (should be 'init' or 'systemd')\n", getppid());
    return 0;
}

void quicksort(int x[], int first, int last) {
    int pivot, j, temp, i;

    if (first < last) {
        pivot = first;
        i = first;
        j = last;
        while (i < j) {
            while (x[i] <= x[pivot] && i < last)
                i++;
            while (x[j] > x[pivot])
                j--;
            if (i < j) {
                temp = x[i];
                x[i] = x[j];
                x[j] = temp;
            }
        }
        temp = x[pivot];
        x[pivot] = x[j];
        x[j] = temp;
        quicksort(x, first, j - 1);
        quicksort(x, j + 1, last);
    }
}


#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void print_sequence(int head, int seq[], int n) {
    printf("%d", head); // start with head position
    for (int i = 0; i < n; ++i) {
        printf(" -> %d", seq[i]);
    }
    printf("\n");
}

/* SSTF */
void sstf(int req[], int n, int head) {
    int *visited = (int*)calloc(n, sizeof(int));
    int *sequence = (int*)malloc(n * sizeof(int));
    int total_movement = 0;
    int current = head;

    for (int i = 0; i < n; ++i) {
        int closest = -1, min_dist = INT_MAX;
        for (int j = 0; j < n; ++j) {
            if (!visited[j]) {
                int d = abs(req[j] - current);
                if (d < min_dist) {
                    min_dist = d;
                    closest = j;
                }
            }
        }
        visited[closest] = 1;
        sequence[i] = req[closest];
        total_movement += min_dist;
        current = req[closest];
    }

    printf("SSTF order: ");
    print_sequence(head, sequence, n);
    printf("Total head movement (SSTF): %d\n\n", total_movement);

    free(visited);
    free(sequence);
}

/* SCAN (head moves toward higher tracks first) */
void scan_algo(int req[], int n, int head, int disk_size) {
    int *arr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; ++i) arr[i] = req[i];

    int cmp(const void *a, const void *b) {
        return (*(int*)a - *(int*)b);
    }
    qsort(arr, n, sizeof(int), cmp);

    int idx = 0;
    while (idx < n && arr[idx] < head) idx++;

    int *sequence = (int*)malloc(n * sizeof(int));
    int seq_len = 0, total_movement = 0, current = head;

    // Move toward higher tracks first
    for (int i = idx; i < n; ++i) {
        sequence[seq_len++] = arr[i];
        total_movement += abs(arr[i] - current);
        current = arr[i];
    }

    // Then move toward lower tracks
    for (int i = idx - 1; i >= 0; --i) {
        sequence[seq_len++] = arr[i];
        total_movement += abs(arr[i] - current);
        current = arr[i];
    }

    printf("SCAN (outward first) order: ");
    print_sequence(head, sequence, seq_len);
    printf("Total head movement (SCAN): %d\n\n", total_movement);

    free(arr);
    free(sequence);
}

/* C-LOOK */
void clook_algo(int req[], int n, int head) {
    int *arr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; ++i) arr[i] = req[i];

    int cmp(const void *a, const void *b) {
        return (*(int*)a - *(int*)b);
    }
    qsort(arr, n, sizeof(int), cmp);

    int idx = 0;
    while (idx < n && arr[idx] < head) idx++;

    int *sequence = (int*)malloc(n * sizeof(int));
    int seq_len = 0, total_movement = 0, current = head;

    // Move outward first
    for (int i = idx; i < n; ++i) {
        sequence[seq_len++] = arr[i];
        total_movement += abs(arr[i] - current);
        current = arr[i];
    }

    // Then jump to smallest request
    for (int i = 0; i < idx; ++i) {
        sequence[seq_len++] = arr[i];
        total_movement += abs(arr[i] - current);
        current = arr[i];
    }

    printf("C-LOOK (outward first) order: ");
    print_sequence(head, sequence, seq_len);
    printf("Total head movement (C-LOOK): %d\n\n", total_movement);

    free(arr);
    free(sequence);
}

int main() {
    int n;
    printf("Enter number of requests: ");
    scanf("%d", &n);

    int *requests = (int*)malloc(n * sizeof(int));
    printf("Enter %d request track numbers:\n", n);
    for (int i = 0; i < n; ++i)
        scanf("%d", &requests[i]);

    int head, disk_size;
    printf("Enter initial head position: ");
    scanf("%d", &head);
    printf("Enter disk size: ");
    scanf("%d", &disk_size);

    printf("\nAssuming head moves away from spindle (toward higher tracks)\n\n");

    sstf(requests, n, head);
    scan_algo(requests, n, head, disk_size);
    clook_algo(requests, n, head);

    free(requests);
    return 0;
}


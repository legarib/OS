#include <stdio.h>
#include <stdlib.h>

#define MAX 30

int pages[MAX], n, frames;

void enterData() {
    printf("Enter length of page reference sequence: ");
    scanf("%d", &n);
    printf("Enter the page reference sequence: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &pages[i]);
    printf("Enter number of frames: ");
    scanf("%d", &frames);
}

void fcfs() {
    int frame[MAX], index = 0, faults = 0;
    for (int i = 0; i < frames; i++) frame[i] = -1;

    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < frames; j++)
            if (frame[j] == pages[i]) { found = 1; break; }

        if (!found) {
            frame[index] = pages[i];
            index = (index + 1) % frames;
            faults++;
        }

        printf("\nFor %d: ", pages[i]);
        for (int k = 0; k < frames && frame[k] != -1; k++)
            printf("%d ", frame[k]);
    }
    printf("\nTotal number of page faults: %d\n", faults);
}

int main() {
    int ch;
    while (1) {
        printf("\n*** PAGE REPLACEMENT ALGORITHM: FCFS ***");
        printf("\n1. Enter Data\n2. FCFS\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: enterData(); break;
            case 2: fcfs(); break;
            case 3: exit(0);
            default: printf("\nInvalid Choice!\n");
        }
    }
}


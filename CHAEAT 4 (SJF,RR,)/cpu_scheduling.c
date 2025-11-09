#include <stdio.h>

int main() {
    int NOP, i, j, y, quant;
    int bt[10], at[10], temp[10];   // Burst times, Arrival times, temp storage
    int wt[10], tat[10];
    float avg_wt, avg_tat;

    printf("Enter total number of processes: ");
    scanf("%d", &NOP);
    y = NOP;

    for(i = 0; i < NOP; i++) {
        printf("\nEnter Arrival and Burst time of Process[%d]\n", i + 1);
        printf("Arrival time: ");
        scanf("%d", &at[i]);
        printf("Burst time: ");
        scanf("%d", &bt[i]);
        temp[i] = bt[i];  // store original burst time
    }

    // ------------------- SJF Preemptive (Shortest Remaining Time First) -------------------
    int rem_bt[10];
    for(i = 0; i < NOP; i++) rem_bt[i] = bt[i];

    int complete = 0, t = 0, min_bt, shortest;
    int check;

    for(i = 0; i < NOP; i++) wt[i] = 0;

    while(complete != NOP) {
        min_bt = 1e9;
        shortest = -1;
        check = 0;

        for(i = 0; i < NOP; i++) {
            if(at[i] <= t && rem_bt[i] > 0 && rem_bt[i] < min_bt) {
                min_bt = rem_bt[i];
                shortest = i;
                check = 1;
            }
        }

        if(check == 0) { t++; continue; }

        rem_bt[shortest]--;
        t++;

        if(rem_bt[shortest] == 0) {
            complete++;
            wt[shortest] = t - bt[shortest] - at[shortest];
            if(wt[shortest] < 0) wt[shortest] = 0;
            tat[shortest] = wt[shortest] + bt[shortest];
        }
    }

    // Print SJF results
    avg_wt = avg_tat = 0;
    printf("\n--- Shortest Job First (Preemptive) ---\n");
    printf("P#\tAT\tBT\tWT\tTAT\n");
    for(i = 0; i < NOP; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n", i+1, at[i], bt[i], wt[i], tat[i]);
        avg_wt += wt[i];
        avg_tat += tat[i];
    }
    printf("Average WT = %.2f\n", avg_wt/NOP);
    printf("Average TAT = %.2f\n", avg_tat/NOP);

    // ------------------- Round Robin -------------------
    for(i = 0; i < NOP; i++) temp[i] = bt[i];  // reset burst times
    int rem = NOP;
    printf("\nEnter Time Quantum for Round Robin: ");
    scanf("%d", &quant);

    int sum = 0, count;

    // Initialize waiting/turnaround arrays
    for(i = 0; i < NOP; i++) wt[i] = tat[i] = 0;

    printf("\n--- Round Robin ---\n");
    printf("P#\tAT\tBT\tWT\tTAT\n");

    while(rem != 0) {
        count = 0;
        for(i = 0; i < NOP; i++) {
            if(at[i] <= sum && temp[i] > 0) {
                if(temp[i] <= quant) {
                    sum += temp[i];
                    temp[i] = 0;
                    count = 1;
                } else {
                    temp[i] -= quant;
                    sum += quant;
                }

                if(temp[i] == 0 && count == 1) {
                    rem--;
                    wt[i] = sum - bt[i] - at[i];
                    if(wt[i] < 0) wt[i] = 0;
                    tat[i] = wt[i] + bt[i];
                    printf("P%d\t%d\t%d\t%d\t%d\n", i+1, at[i], bt[i], wt[i], tat[i]);
                    count = 0;
                }
            }
        }

        // Advance time if no process is ready
        int ready = 0;
        for(i = 0; i < NOP; i++)
            if(temp[i] > 0 && at[i] <= sum) ready = 1;
        if(ready == 0) sum++;
    }

    // Calculate averages
    avg_wt = avg_tat = 0;
    for(i = 0; i < NOP; i++) {
        avg_wt += wt[i];
        avg_tat += tat[i];
    }
    printf("Average WT = %.2f\n", avg_wt/NOP);
    printf("Average TAT = %.2f\n", avg_tat/NOP);

    return 0;
}


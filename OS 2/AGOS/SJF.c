// FILE: SJF_Preemptive.c
// DESCRIPTION:
// This C program implements Shortest Job First (Preemptive) CPU Scheduling.
// The CPU selects the process with the smallest remaining burst time.
// If a new process arrives with a shorter remaining time,
// preemption occurs.

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int pid;        // Process ID
    int at;         // Arrival Time
    int bt;         // Burst Time
    int rbt;        // Remaining Burst Time
    int ct;         // Completion Time
    int tat;        // Turnaround Time
    int wt;         // Waiting Time
    int rt;         // Response Time
    int isStarted;  // Flag to detect first execution
} Process;

// ✅ Function to take input from user
int takeInput(Process p[]) {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nProcess P%d\n", i);

        printf("Enter Arrival Time: ");
        scanf("%d", &p[i].at);

        printf("Enter Burst Time: ");
        scanf("%d", &p[i].bt);

        p[i].rbt = p[i].bt; // Remaining burst time = burst time initially
        p[i].ct = p[i].tat = p[i].wt = p[i].rt = 0;
        p[i].isStarted = 0;
        p[i].pid = i;
    }
    return n;
}

// ✅ SJF Preemptive Scheduling
void SJF(Process p[], int n) {
    int time = 0, done = 0;

    while (done < n) {
        int shortest = -1;
        int minBurst = 1e9;

        // Find the process with shortest remaining time among arrived processes
        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && p[i].rbt > 0 && p[i].rbt < minBurst) {
                shortest = i;
                minBurst = p[i].rbt;
            }
        }

        // No process has arrived → idle CPU
        if (shortest == -1) {
            time++;
            continue;
        }

        // First time CPU starts this process → calculate response time
        if (p[shortest].isStarted == 0) {
            p[shortest].isStarted = 1;
            p[shortest].rt = time - p[shortest].at;
        }

        // CPU runs the shortest remaining time process for 1 time unit
        time++;
        p[shortest].rbt--;

        // If finished
        if (p[shortest].rbt == 0) {
            p[shortest].ct = time;
            p[shortest].tat = p[shortest].ct - p[shortest].at;
            p[shortest].wt = p[shortest].tat - p[shortest].bt;
            done++;
        }
    }
}

// ✅ Function to print output
void printOutput(Process p[], int n) {
    printf("\nProcess  AT  BT  CT  TAT  WT  RT\n");
    for (int i = 0; i < n; i++) {
        printf("P%d      %d   %d   %d   %d    %d   %d\n",
               p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt, p[i].rt);
    }
}

int main() {
    Process p[20];
    int n = takeInput(p);

    SJF(p, n);
    printOutput(p, n);

    return 0;
}

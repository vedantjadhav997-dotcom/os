// FILE: RoundRobin.c
// DESCRIPTION:
// This C program implements Round Robin CPU Scheduling.
// Each process gets equal CPU time slice (Time Quantum).
// If process not completed in that slice → it goes back to READY QUEUE.

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int pid;       // Process ID
    int at;        // Arrival Time
    int bt;        // Burst Time
    int rbt;       // Remaining Burst Time
    int ct;        // Completion Time
    int tat;       // Turnaround Time
    int wt;        // Waiting Time
    int rt;        // Response Time
    int isStarted; // Flag to check first execution
} Process;

// ✅ Function to take input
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

        p[i].rbt = p[i].bt;
        p[i].ct = p[i].tat = p[i].wt = p[i].rt = 0;
        p[i].isStarted = 0;
        p[i].pid = i;
    }
    return n;
}

// ✅ Round Robin Algorithm
void RoundRobin(Process p[], int n, int tq) {
    int time = 0, done = 0;

    while (done < n) {
        int progress = 0;

        for (int i = 0; i < n; i++) {
            if (p[i].rbt > 0 && p[i].at <= time) {

                // Mark response time on 1st execution
                if (p[i].isStarted == 0) {
                    p[i].rt = time - p[i].at;
                    p[i].isStarted = 1;
                }

                // Decide execution time
                int exec = (p[i].rbt > tq) ? tq : p[i].rbt;

                // Run process
                p[i].rbt -= exec;
                time += exec;
                progress = 1;

                // If finished
                if (p[i].rbt == 0) {
                    p[i].ct = time;
                    p[i].tat = p[i].ct - p[i].at;
                    p[i].wt = p[i].tat - p[i].bt;
                    done++;
                }
            }
        }

        if (!progress)
            time++; // CPU idle
    }
}

// ✅ Output printing
void printOutput(Process p[], int n) {
    printf("\nProcess  AT  BT  CT  TAT  WT  RT\n");

    for (int i = 0; i < n; i++) {
        printf("P%d      %d   %d   %d   %d    %d   %d\n",
               p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt, p[i].rt);
    }
}

int main() {
    Process p[20];
    int tq;

    int n = takeInput(p);

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    RoundRobin(p, n, tq);
    printOutput(p, n);

    return 0;
}

// FILE: bankers_algorithm_dynamic_final.c
// DESCRIPTION: Implementation of the Banker's Deadlock Avoidance Algorithm, 
// including the Safety Algorithm and the Resource Request Algorithm.
#include <stdio.h>
#include <stdbool.h>

#define MAX_SIZE 10 // Max number of processes or resources

// Function 1: Calculates the Need Matrix

void calculateNeed(int need[][MAX_SIZE], int max[][MAX_SIZE], int
alloc[][MAX_SIZE], int n, int m) {
    // Need[i][j] = Max[i][j] - Allocation[i][j]
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            // Need is the remaining resource quantity process i requires to finish
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }
}

// Function 2: Checks if the current state is safe and finds the safe sequence
// Returns 1 (safe) or 0 (unsafe)
int isSafe(int n, int m, int avail[], int alloc[][MAX_SIZE], int
need[][MAX_SIZE]) {
    // f[]: Finish array (tracks if a process has completed: 0=No, 1=Yes)
    // ans[]: Stores the safe sequence order
    int f[n], ans[n], ind = 0;

    // Initialize all processes as NOT finished (0)
    for (int i = 0; i < n; i++) f[i] = 0;

    // Work[]: Temporary array initialized to the current Available resources
    int work[m];
    for (int i = 0; i < m; i++) work[i] = avail[i];

    int count = 0; // Number of processes successfully finished
    
    // Loop until all processes are finished or no safe sequence can be found
    while (count < n) {
        int found = 0; // Flag to track if a process was finished in this iteration
        
        // Iterate through all processes
        for (int i = 0; i < n; i++) {
            // Check only processes that have NOT finished yet
            if (f[i] == 0) { 
                int flag = 1; // Assume process 'i' can be satisfied (flag = 1)

                // Check if Process i's Need is less than or equal to Work
                for (int j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        // Not enough resources: need > work
                        flag = 0; // Process i cannot be satisfied yet
                        break;
                    }
                }

                // If Process i can be satisfied (flag is still 1)
                if (flag) {
                    // 1. Release resources: Work = Work + Allocation[i]
                    for (int k = 0; k < m; k++) {
                        work[k] += alloc[i][k];
                    }
                    // 2. Add to safe sequence and mark as finished
                    ans[ind++] = i;
                    f[i] = 1;
                    found = 1; // Mark that we found a process in this iteration
                    count++;
                }
            }
        }

        // If 'found' is 0 after checking all processes, the system is UNSAFE
        if (!found) {
           printf("The system is not in a safe state.\n");
           return 0; // Unsafe
        }
    }

    // If the loop completes (count == n), the system is safe
    printf("The system is in a safe state.\nSafe sequence: ");
    for (int i = 0; i < n - 1; i++) printf("P%d -> ", ans[i]);
    printf("P%d\n", ans[n - 1]);

    return 1; // Safe
}

// Function 3: Simulates a Resource Request (Deadlock Avoidance Check)
void resourceRequest(int n, int m, int avail[], int
max[][MAX_SIZE], int alloc[][MAX_SIZE], int need[][MAX_SIZE]) {
    int request[m], p; // request[]: the requested resources, p: process number

    printf("\n--- Resource Request Simulation ---\n");
    printf("Enter the process number (0 to %d): ", n - 1);
    scanf("%d", &p);

    printf("Enter the requested resources (R1 R2 ...):\n");
    for (int i = 0; i < m; i++) scanf("%d", &request[i]);

    // Step 1: Check request against Need and Available (Pre-checks)
    for (int i = 0; i < m; i++) {
        // If Request > Need (Error: asking for more than initially promised)
        if (request[i] > need[p][i]) {
            printf("Error: Process has exceeded its maximum claim (Request > Need).\n");
            return;
        }
        // If Request > Available (Wait: resources are not physically present)
        if (request[i] > avail[i]) {
            printf("Error: Resources not immediately available (Request > Available). Wait.\n");
            return;
        }
    }

    // Step 2: Tentatively grant the request (Trial Allocation)
    for (int i = 0; i < m; i++) {
        avail[i] -= request[i];       // Reduce Available
        alloc[p][i] += request[i];    // Increase Allocation for process P
        need[p][i] -= request[i];     // Reduce Need for process P
    }

    // Step 3: Check safety with the new state
    if (isSafe(n, m, avail, alloc, need)) {
        printf("Request granted. System remains in a safe state.\n");
    } else {
        // Step 4: If unsafe, rollback the changes (Crucial!)
        printf("Request denied. Rolling back to original state.\n");
        for (int i = 0; i < m; i++) {
            avail[i] += request[i];   // Restore Available
            alloc[p][i] -= request[i]; // Restore Allocation
            need[p][i] += request[i];  // Restore Need
        }
    }
}

// --- Main Program ---
int main() {
    int n, m; // n: processes, m: resources

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter the number of resources: ");
    scanf("%d", &m);

    // Matrices and Vectors
    int alloc[MAX_SIZE][MAX_SIZE], max[MAX_SIZE][MAX_SIZE], avail[MAX_SIZE], need[MAX_SIZE][MAX_SIZE];

    printf("Enter the Allocation matrix (current resources held) (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &alloc[i][j]);
        }
    }

    printf("Enter the Max matrix (max resources needed) (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    printf("Enter the Available resources:\n");
    for (int i = 0; i < m; i++) {
        scanf("%d", &avail[i]);
    }
    
    // Calculate the Need matrix before the first safety check
    calculateNeed(need, max, alloc, n, m);

    // Initial safety check
    if (isSafe(n, m, avail, alloc, need)) {
        // If safe, allow a resource request simulation
        resourceRequest(n, m, avail, max, alloc, need);
    } else {
        printf("Cannot proceed with requests as the initial state is unsafe.\n");
    }

    return 0;
}

// Enter number of processes: 5
// Enter number of resources: 3

// Enter Allocation Matrix:
// 0 1 0
// 2 0 0
// 3 0 2
// 2 1 1
// 0 0 2

// Enter Max Matrix:
// 7 5 3
// 3 2 2
// 9 0 2
// 2 2 2
// 4 3 3

// Enter Available Resources: 3 3 2
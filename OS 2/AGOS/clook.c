// FILE: CLOOK.c
// DESCRIPTION:
//   Implementation of the C-LOOK Disk Scheduling Algorithm.
//   The arm moves in one direction, services all requests,
//   then jumps back to the first request without going to the disk end.

#include <stdio.h>
#include <stdlib.h> // For abs()

int CLOOK() {

    int RQ[100];        // Request queue
    int n;              // Number of requests
    int TotalHeadMovement = 0; 
    int initial;        // Initial head position
    int move;           // Direction (0 = left, 1 = right)
    int size_of_disk;   // Max size (not used in CLOOK but entered)

    // Input disk size
    printf("Enter the size of disk: ");
    scanf("%d", &size_of_disk);

    // Input number of disk requests
    printf("Enter number of requests: ");
    scanf("%d", &n);

    // Input request queue
    printf("Enter the requests:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &RQ[i]);
    }

    // Input initial head position
    printf("Enter the initial head position: ");
    scanf("%d", &initial);

    // Input direction
    // 0 = lower cylinder direction
    // 1 = higher cylinder direction
    printf("Enter direction (0 = lower, 1 = higher): ");
    scanf("%d", &move);

    // Step 1: Sort the request array in ascending order
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (RQ[j] > RQ[j + 1]) {
                int temp = RQ[j];
                RQ[j] = RQ[j + 1];
                RQ[j + 1] = temp;
            }
        }
    }

    // Step 2: Find first index greater than initial head
    int index = 0;
    while (index < n && RQ[index] < initial) {
        index++;
    }

    printf("\nService order: ");

    // Case 1: Move towards higher cylinders
    if (move == 1) {

        // Service requests ahead of the head
        for (int i = index; i < n; i++) {
            TotalHeadMovement += abs(RQ[i] - initial);
            initial = RQ[i];
            printf("%d ", initial);
        }

        // Jump back to the smallest request
        if (index > 0) {
            TotalHeadMovement += abs(initial - RQ[0]);
            initial = RQ[0];
            printf("%d ", initial);

            // Service remaining lower requests
            for (int i = 1; i < index; i++) {
                TotalHeadMovement += abs(RQ[i] - initial);
                initial = RQ[i];
                printf("%d ", initial);
            }
        }
    }

    // Case 2: Move towards lower cylinders
    else {

        // Service requests lower than initial
        for (int i = index - 1; i >= 0; i--) {
            TotalHeadMovement += abs(RQ[i] - initial);
            initial = RQ[i];
            printf("%d ", initial);
        }

        // Jump to the highest request
        if (index < n) {
            TotalHeadMovement += abs(initial - RQ[n - 1]);
            initial = RQ[n - 1];
            printf("%d ", initial);

            // Service remaining higher requests
            for (int i = n - 2; i >= index; i--) {
                TotalHeadMovement += abs(RQ[i] - initial);
                initial = RQ[i];
                printf("%d ", initial);
            }
        }
    }

    printf("\nTotal head movement: %d\n", TotalHeadMovement);
    return 0;
}

int main() {
    CLOOK();
    return 0;
}


// Enter the size of disk : 
// 200
// Enter the no of requests: 8
// Enter the requests:
// 98 183 37 122 14 124 65 67
// Enter the initial head position: 53
// Enter the direction of traversal (0: lower, 1: higher): 1
// Output
// Index: 3
// 65    67    98    122    124    14    37    
// Total movement covered: 208

// FILE: CSCAN.c
// DESCRIPTION:
//   C-SCAN (Circular SCAN) Disk Scheduling Algorithm
//   Head moves in one direction only (left or right)
//   Goes until the end of disk, then jumps to start, and continues

#include <stdio.h>
#include <stdlib.h> // for abs()

int main() {

    int size_of_disk;     // Maximum disk size (last cylinder is size_of_disk - 1)
    int initial_head;     // Starting head position
    int direction;        // 0 = lower direction, 1 = higher direction
    int n;                // Number of requests
    int index = 0;
    int total_movement = 0;

    // Step 1: Get disk size
    printf("Enter size of disk:\n");
    scanf("%d", &size_of_disk);

    // Step 2: Get number of requests
    printf("Enter number of requests:\n");
    scanf("%d", &n);

    int req[n];

    // Step 3: Enter the request queue
    printf("Enter the requests:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &req[i]);
    }

    // Step 4: Initial head position
    printf("Enter initial head position:\n");
    scanf("%d", &initial_head);

    // Step 5: Direction (0=lower, 1=higher)
    printf("Enter direction (0=lower, 1=higher):\n");
    scanf("%d", &direction);

    // Step 6: Sort the request array
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (req[j] > req[j + 1]) {
                int temp = req[j];
                req[j] = req[j + 1];
                req[j + 1] = temp;
            }
        }
    }

    // Step 7: Find the first request greater than initial head
    for (int i = 0; i < n; i++) {
        if (req[i] > initial_head) {
            index = i;
            break;
        }
    }

    printf("\nIndex where head starts: %d\n", index);
    printf("Service Order:\n");

    // Step 8: If direction = high (towards end of disk)
    if (direction == 1) {

        // Move from index to highest request
        for (int i = index; i < n; i++) {
            total_movement += abs(req[i] - initial_head);
            initial_head = req[i];
            printf("%d  ", initial_head);
        }

        // Move to last cylinder (disk end)
        total_movement += abs((size_of_disk - 1) - initial_head);
        initial_head = size_of_disk - 1;
        printf("%d  ", initial_head);

        // Jump to cylinder 0 (circular behaviour)
        total_movement += abs(initial_head - 0);
        initial_head = 0;
        printf("%d  ", initial_head);

        // Move from beginning to just before index
        for (int i = 0; i < index; i++) {
            total_movement += abs(req[i] - initial_head);
            initial_head = req[i];
            printf("%d  ", initial_head);
        }
    }

    // Step 9: If direction = low (towards 0)
    else {

        // Move from left side of array down to smallest request
        for (int i = index - 1; i >= 0; i--) {
            total_movement += abs(initial_head - req[i]);
            initial_head = req[i];
            printf("%d  ", initial_head);
        }

        // Move to cylinder 0
        total_movement += abs(initial_head - 0);
        initial_head = 0;
        printf("%d  ", initial_head);

        // Jump to highest cylinder (disk end)
        total_movement += abs(initial_head - (size_of_disk - 1));
        initial_head = size_of_disk - 1;
        printf("%d  ", initial_head);

        // Move from highest downward to index
        for (int i = n - 1; i >= index; i--) {
            total_movement += abs(initial_head - req[i]);
            initial_head = req[i];
            printf("%d  ", initial_head);
        }
    }

    // Final output
    printf("\n\nTotal movement covered: %d\n", total_movement);

    return 0;
}


// Enter the size of disk (e.g., 200 for 0-199): 200 
// Enter the No of requests: 8 
// Enter the requests: 98 183 37 122 14 124 65 67 
// Enter the initial head position: 53 
// Enter the direction of traversal (0: lower and 1: higher): 1 
// Index: 4
//  Sequence: 53 65 67 98 122 124 183 199 0 14 37 
// Total movement covered: 388

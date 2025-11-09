// FILE: SSTF.c
// DESCRIPTION:
//   SSTF (Shortest Seek Time First) Disk Scheduling Algorithm
//   Selects the request closest to current head position
//   Reduces total head movement compared to FCFS

#include <stdio.h>
#include <stdlib.h> // for abs()
#include <limits.h> // for INT_MAX

// Function to find the closest unvisited request
int find_min_index(int req_queue[], int visited[], int head_pos, int n) {

    int min = INT_MAX;   // To store minimum distance found so far
    int index = -1;      // Stores index of request to service next

    // Check all requests
    for (int i = 0; i < n; i++) {

        // If request not serviced AND distance smaller than current minimum
        if (!visited[i] && abs(head_pos - req_queue[i]) < min) {
            index = i; 
            min = abs(head_pos - req_queue[i]);
        }
    }

    return index;
}

// SSTF algorithm: pick closest request each time
void sstf(int req_queue[], int visited[], int head_pos, int n) {

    int min_index;
    int total_head_movement = 0;

    // Each iteration services one closest request
    for (int i = 0; i < n; i++) {

        // Find next nearest request
        min_index = find_min_index(req_queue, visited, head_pos, n);

        visited[min_index] = 1; // Mark request as serviced

        total_head_movement += abs(head_pos - req_queue[min_index]); // add movement
        head_pos = req_queue[min_index]; // move head to that request

        printf("%d  ", head_pos); // print servicing order
    }

    printf("\nTotal head movement: %d\n", total_head_movement);
}

int main() {

    int no_of_tracks;
    int n;
    int head_pos;

    printf("Enter total number of tracks on disk:\n");
    scanf("%d", &no_of_tracks);

    printf("Enter number of requests:\n");
    scanf("%d", &n);

    int req_queue[n];

    printf("Enter the requests:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &req_queue[i]);
    }

    printf("Enter the initial head position:\n");
    scanf("%d", &head_pos);

    // Array to keep track of which requests are serviced
    int visited[n];
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    printf("\nService Order:\n");
    sstf(req_queue, visited, head_pos, n);

    return 0;
}


// Enter the total number of tracks disk contains : 200 
// Enter the no of requests: 8 
// Enter the requests : 98 183 37 122 14 124 65 67 
// Enter the head position : 53 
// OUTPUT : Sequence: 53 65 67 37 14 98 122 124 183 
// No of heads : 208

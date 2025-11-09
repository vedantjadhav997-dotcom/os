// FILE: lru_page_replacement_commented.c
// DESCRIPTION: Implementation of the Least Recently Used (LRU) Page Replacement Algorithm.
// Uses reference history to decide which page to replace when a new page causes a fault.

#include <stdio.h>

// --- FUNCTION: LRU PAGE REPLACEMENT ---
void lru(char string[], int frameSize, int count) {
    int faults = 0;               // Counter for total page faults
    int end = 0;                  // Number of pages currently in frame
    char frame[frameSize];        // Array representing memory frames
    int recent[frameSize];        // Array to store "last used" time of each page

    // --- Print Header ---
    printf("Page\tFrame\t\tPage Fault\n");
    printf("=====================================\n");

    // --- Traverse the reference string (each page one by one) ---
    for (int i = 0; i < count; i++) {
        int found = 0; // Flag to check if page is already in frame
        int min = 0;   // Will hold the index of the least recently used page

        // Step 1: Check if the page is already in the frame (Page Hit)
        for (int j = 0; j < end; j++) {
            if (frame[j] == string[i]) {
                found = 1;        // Page found
                recent[j] = i;    // Update its last used time
                break;
            }
        }

        // Step 2: If page NOT found → PAGE FAULT
        if (!found) {
            faults++;

            // Case 1: Frame has space → add new page
            if (end < frameSize) {
                frame[end] = string[i];
                recent[end] = i;  // Store current time/index as "recently used"
                end++;
            } 
            // Case 2: Frame is full → Replace least recently used page
            else {
                // Find the least recently used page (smallest recent value)
                for (int j = 1; j < end; j++) {
                    if (recent[j] < recent[min])
                        min = j;
                }
                frame[min] = string[i];  // Replace that page
                recent[min] = i;         // Update with current time/index
            }

            // Print frame status (after fault)
            printf("%c\t", string[i]);
            for (int k = 0; k < end; k++) {
                printf("%c ", frame[k]);
            }
            printf("\t\tY (Page Fault)\n");
        } 
        // Step 3: If page already in frame → No fault (hit)
        else {
            printf("%c\t", string[i]);
            for (int k = 0; k < end; k++) {
                printf("%c ", frame[k]);
            }
            printf("\t\tN (No Fault)\n");
        }
    }

    // Step 4: Final total page faults
    printf("=====================================\n");
    printf("Total Page Faults: %d\n", faults);
}

// --- MAIN PROGRAM ---
int main() {
    char string[50];   // Reference string (sequence of page numbers)
    int frameSize, count = 0;

    // Step 1: Input reference string
    printf("Enter the reference string: ");
    scanf("%s", string);   // Example: 7012030

    // Step 2: Input number of frames
    printf("Enter the frame size: ");
    scanf("%d", &frameSize);

    // Step 3: Count number of pages in reference string
    while (string[count] != '\0') count++;

    // Step 4: Run LRU algorithm
    lru(string, frameSize, count);

    return 0;
}

// Input

// Reference string: 7012030
// Frame size: 3
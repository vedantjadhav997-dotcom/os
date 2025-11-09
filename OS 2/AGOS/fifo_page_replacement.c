// FILE: fifo_page_replacement_commented.c
// DESCRIPTION: Implementation of the FIFO Page Replacement Algorithm.
// Demonstrates how pages are loaded into frames and replaced when full.

#include <stdio.h>

// --- Function: FIFO Page Replacement ---
void fifo(char string[], int frameSize, int count) {
    int faults = 0;          // Counter for total page faults
    int front = 0, end = 0;  // 'front' → index of oldest page, 'end' → number of pages currently in frame
    char frame[frameSize];   // Array representing memory frames

    // --- Display Table Header ---
    printf("Page\tFrame\t\tPage Fault\n");
    printf("===================================\n");

    // --- Traverse each page in the reference string ---
    for (int i = 0; i < count; i++) {
        int found = 0; // Flag to check if page is already in frame

        // --- Step 1: Check if page is already present (Hit or Miss) ---
        for (int j = 0; j < end; j++) {
            if (frame[j] == string[i]) { // Page found in frame
                found = 1;
                break;
            }
        }

        // --- Step 2: If page NOT found → PAGE FAULT occurs ---
        if (!found) { 
            faults++; // Increment page fault count

            // Case 1: Frame still has empty space
            if (end < frameSize) {
                frame[end++] = string[i]; // Add new page at next empty position
            } 
            // Case 2: Frame is full → Replace oldest page (FIFO)
            else {
                frame[front] = string[i]; // Replace page at 'front'
                front = (front + 1) % frameSize; // Move front circularly
            }

            // Display current frame contents
            printf("%c\t", string[i]);
            for (int k = 0; k < end; k++) {
                printf("%c ", frame[k]);
            }
            printf("\t\tY (Page Fault)\n");
        } 
        // --- Step 3: If page is found (Hit) ---
        else {
            printf("%c\t", string[i]);
            for (int k = 0; k < end; k++) {
                printf("%c ", frame[k]);
            }
            printf("\t\tN (No Fault)\n");
        }
    }

    // --- Step 4: Display total faults ---
    printf("===================================\n");
    printf("Total Page Faults: %d\n", faults);
}

// --- MAIN PROGRAM ---
int main() {
    char string[50]; // To store reference string (sequence of page numbers/characters)
    int frameSize, count = 0;

    // --- Step 1: Input reference string ---
    printf("Enter the reference string: ");
    scanf("%s", string); // Example: "70120304230321201701"

    // --- Step 2: Input frame size ---
    printf("Enter the frame size: ");
    scanf("%d", &frameSize);

    // --- Step 3: Count total number of pages in the reference string ---
    while (string[count] != '\0') count++;

    // --- Step 4: Call FIFO function ---
    fifo(string, frameSize, count);

    return 0;
}

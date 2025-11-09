// FILE: optimal_page_replacement_commented.c
// DESCRIPTION: Implementation of the OPTIMAL Page Replacement Algorithm.
// The algorithm replaces the page that will not be used for the longest time in the future.

#include <stdio.h>

// --- FUNCTION: OPTIMAL PAGE REPLACEMENT ALGORITHM ---
void optimal(char string[], int frameSize, int count) {
    int faults = 0;         // Counts total number of page faults
    int end = 0;            // Number of pages currently loaded into frames
    char frame[frameSize];  // Array to represent physical memory frames

    // --- Header for Output Display ---
    printf("Page\tFrame\t\tPage Fault\n");
    printf("====================================\n");

    // --- Traverse the reference string (one page at a time) ---
    for (int i = 0; i < count; i++) {
        int found = 0; // Flag to check if current page is already in frame

        // Step 1: Check if page already exists in memory (Page Hit)
        for (int j = 0; j < end; j++) {
            if (frame[j] == string[i]) {
                found = 1; // Page found → no fault
                break;
            }
        }

        // Step 2: If page not found → PAGE FAULT occurs
        if (!found) {
            faults++;

            // Case 1: Frame not full → directly insert the new page
            if (end < frameSize) {
                frame[end++] = string[i];
            }
            // Case 2: Frame full → need to find which page to replace optimally
            else {
                int replace = -1;  // Index of page to replace
                int farthest = i;  // Position of page used farthest in the future

                // For each page currently in the frame
                for (int j = 0; j < end; j++) {
                    int k;
                    // Look ahead in the future reference string
                    for (k = i + 1; k < count; k++) {
                        if (frame[j] == string[k]) break; // Page found in future
                    }

                    // Case A: Page is never used again → best choice to replace
                    if (k == count) {
                        replace = j;
                        break;
                    }

                    // Case B: Page is used but farthest in the future
                    if (k > farthest) {
                        farthest = k;
                        replace = j;
                    }
                }

                // Replace the chosen page with the current page
                if (replace != -1)
                    frame[replace] = string[i];
            }

            // Display after a page fault
            printf("%c\t", string[i]);
            for (int k = 0; k < end; k++) {
                printf("%c ", frame[k]);
            }
            printf("\t\tY (Page Fault)\n");
        } 
        // Step 3: If page already in frame (No Fault)
        else {
            printf("%c\t", string[i]);
            for (int k = 0; k < end; k++) {
                printf("%c ", frame[k]);
            }
            printf("\t\tN (No Fault)\n");
        }
    }

    // Step 4: Display total page faults
    printf("====================================\n");
    printf("Total Page Faults: %d\n", faults);
}

// --- MAIN PROGRAM ---
int main() {
    char string[50]; // Reference string
    int frameSize, count = 0;

    // --- Step 1: Get user input for reference string ---
    printf("Enter the reference string: ");
    scanf("%s", string); // Example: 70120304230321201701

    // --- Step 2: Get number of frames ---
    printf("Enter the frame size: ");
    scanf("%d", &frameSize);

    // --- Step 3: Count how many pages are in the reference string ---
    while (string[count] != '\0') count++;

    // --- Step 4: Run the Optimal Page Replacement algorithm ---
    optimal(string, frameSize, count);

    return 0;
}

// Input
// Reference string: 7012030
// Frame size: 3

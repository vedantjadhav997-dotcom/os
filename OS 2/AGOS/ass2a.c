#include<stdio.h>
#include<pthread.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>


// -------------------- BUBBLE SORT FUNCTION --------------------
// Repeatedly compares adjacent elements and swaps them if in wrong order.
// Time complexity: O(n^2)
void bubbleSort(int nums[], int n){
    for(int i = 0; i < n - 1; i++){          // Outer loop for number of passes
        for(int j = 0; j < n - i - 1; j++){  // Inner loop for comparisons
            if(nums[j] > nums[j + 1]){       // Swap if the previous element is bigger
                int temp = nums[j];
                nums[j] = nums[j + 1];
                nums[j + 1] = temp;
            }
        }
    }
}

// -------------------- SELECTION SORT FUNCTION --------------------
// Finds the minimum element in the unsorted part and places it at the start.
// Time complexity: O(n^2)
void selectionSort(int nums[], int n){
    for(int i = 0; i < n - 1; i++){      // i is the boundary of sorted/unsorted parts
        int minIndex = i;                // Assume the current element is minimum

        for(int j = i + 1; j < n; j++){  // Search for the smallest number in remaining array
            if(nums[j] < nums[minIndex]){
                minIndex = j;           // Update the index of minimum element
            }
        }

        // Swap the found minimum element with element at i
        int temp = nums[minIndex];
        nums[minIndex] = nums[i];
        nums[i] = temp;
    }
}

// -------------------- PRINT FUNCTION --------------------
void printNums(int nums[], int n){
    printf("Sorted array : ");
    for(int i = 0; i < n; i++){
        printf("%d ", nums[i]);
    }
    printf("\n");
}


// -------------------- MAIN FUNCTION --------------------
int main(){
    int n;

    // Taking number of elements from user
    printf("Enter no. of elements in array : ");
    scanf("%d", &n);

    int nums[n]; // Array declaration

    printf("Enter the array elements : ");
    for(int i = 0; i < n; i++){
        scanf("%d", &nums[i]);  // Taking user input for array
    }

    pid_t pid = fork();  // Create child process

    if(pid < 0){
        printf("Fork failed! Something went wrong.\n");  // Error in creating a process
    }

    // ------------------- CHILD PROCESS -------------------
    else if(pid == 0){
        printf("\nInside the child process, PID: %d\n", getpid());
        bubbleSort(nums, n);     // Child uses bubble sort
        printf("Child Process Sorted Output (Bubble Sort):\n");
        printNums(nums, n);
    }

    // ------------------- PARENT PROCESS -------------------
    else{
        printf("\nInside the parent process, PID: %d\n", getpid());
        printf("Waiting for child to finish...\n");

        wait(NULL);  // Parent waits until child completes

        selectionSort(nums, n);  // Parent uses selection sort
        printf("Parent Process Sorted Output (Selection Sort):\n");
        printNums(nums, n);
    }

    return 0;
}

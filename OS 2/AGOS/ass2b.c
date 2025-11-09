#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

// Function to sort array using Bubble Sort
void bubbleSort(int n, int nums[]) {

    for(int i = 0 ; i < n - 1 ; i++) {
        for(int j = 0 ; j < n - i - 1 ; j++) {

            // Swap if current element > next element
            if(nums[j] > nums[j + 1]) {
                int temp = nums[j];
                nums[j] = nums[j + 1];
                nums[j + 1] = temp;
            }
        }
    }
}

int main() {

    int n;
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    int nums[n];
    printf("Enter array elements: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &nums[i]);
    }

    // Parent sorts array BEFORE fork
    bubbleSort(n, nums);

    pid_t pid = fork();  // Create child process

    if (pid < 0) {
        printf("Error occurred in fork!\n");
        return 1;
    }

    else if (pid == 0) {
        // Child process

        // Create argument list for execve
        // argv[0] = program name
        // argv[1..n] = sorted array values
        // argv[n+1] = NULL (required by execve)

        char *argv[n + 2];
        argv[0] = "./reverse";  // Name of program to execute

        for (int i = 0; i < n; i++) {
            char *strnum = malloc(10);  // allocate memory for number string
            sprintf(strnum, "%d", nums[i]);  // convert integer to string
            argv[i + 1] = strnum;  // store in argument array
        }

        argv[n + 1] = NULL;  // Last argument must be NULL

        // Load new program (reverse.c)
        execve(argv[0], argv, NULL);

        // If execve fails:
        perror("execve failed!");
        exit(0);
    }

    else {
        // Parent process
        wait(NULL);  // Wait for child to finish
        printf("Inside parent process… child finished execution.\n");
    }

    return 0;
}



#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("No numbers received from parent!\n");
        return 1;
    }

    printf("\nNew program executed using execve()\n");
    printf("Array elements in reverse order: ");

    // argv[1] to argv[n] contains sorted elements
    for (int i = argc - 1; i > 0; i--) {
        printf("%s ", argv[i]);
    }

    printf("\n");

    return 0;
}

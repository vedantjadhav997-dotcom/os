// FILE: shm_writer.c
// DESCRIPTION: Server / Producer program using Shared Memory.
// Creates shared memory, writes data, waits for client, and deletes it.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/stat.h>

#define SZ 4096  // Shared memory size in bytes

int main() {
    int shm_id;        // Shared memory ID
    int *shm_ptr;      // Pointer to shared memory
    int data;          // Data to be written

    // Step 1: Create shared memory segment
    shm_id = shmget(IPC_PRIVATE, SZ, IPC_CREAT | 0666);
    if (shm_id < 0) {
        perror("Error creating shared memory");
        exit(1);
    }

    printf("Shared memory created successfully.\n");
    printf("Shared Memory ID: %d\n", shm_id);

    // Step 2: Attach shared memory to process
    shm_ptr = (int *)shmat(shm_id, NULL, 0);
    if ((int)shm_ptr == -1) {
        perror("Error attaching shared memory");
        exit(1);
    }

    printf("Shared memory attached at address: %p\n", shm_ptr);

    // Step 3: Write data into shared memory
    printf("Enter data to write to shared memory: ");
    scanf("%d", &data);
    *shm_ptr = data;
    printf("Data written to shared memory: %d\n", *shm_ptr);

    // Step 4: Wait for client to read
    printf("Waiting for client to read data...\n");
    sleep(10);

    // Step 5: Detach shared memory
    if (shmdt(shm_ptr) == -1) {
        perror("Error detaching shared memory");
        exit(1);
    }
    printf("Shared memory detached from server.\n");

    // Step 6: Delete shared memory
    if (shmctl(shm_id, IPC_RMID, NULL) == -1) {
        perror("Error deleting shared memory");
        exit(1);
    }
    printf("Shared memory deleted.\n");

    return 0;
}




// FILE: shm_reader.c
// DESCRIPTION: Client / Consumer program using Shared Memory.
// Attaches to shared memory, reads data, and detaches.

#include <stdio.h>
#include <stdlib.h>
#include <sys/shm.h>
#include <unistd.h>

#define SZ 4096  // Must match the writer program

int main() {
    int shm_id;        // Shared memory ID entered by user
    int *shm_ptr;      // Pointer to attach to shared memory

    // Step 1: Get shared memory ID from user
    printf("Enter shared memory ID: ");
    scanf("%d", &shm_id);

    // Step 2: Attach to shared memory
    shm_ptr = (int *)shmat(shm_id, NULL, 0);
    if ((int)shm_ptr == -1) {
        perror("Error attaching to shared memory");
        exit(1);
    }
    printf("Shared memory attached successfully at address: %p\n", shm_ptr);

    // Step 3: Read data from shared memory
    printf("Data read from shared memory: %d\n", *shm_ptr);

    // Step 4: Detach from shared memory
    if (shmdt(shm_ptr) == -1) {
        perror("Error detaching shared memory");
        exit(1);
    }
    printf("Shared memory detached from client.\n");

    return 0;
}



// gcc shm_writer.c -o writer
// ./writer


// gcc shm_reader.c -o reader
// ./reader









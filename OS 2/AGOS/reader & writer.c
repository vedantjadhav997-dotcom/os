
// DESCRIPTION: Solves the Reader-Writer problem with READER PRIORITY.
// Uses one MUTEX and one SEMAPHORE (acting as a binary lock).
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h> // Required for implicit sleep/usleep (though not explicitly used here)

// --- Shared Resources and Control Variables ---
sem_t wrt;              // SEMAPHORE: Controls write access (The Main Lock). Initial value 1.
pthread_mutex_t mutex;  // MUTEX: Protects the shared counter 'numreader'.
int cnt = 1;            // The Shared Data Resource (Writers modify this, Readers read this)
int numreader = 0;      // COUNTER: Tracks how many readers are currently active.

// --- Writer Thread Function ---
void *writer(void *wno)
{   
    // 1. ACQUIRE MAIN LOCK: Blocks if any reader (first one) or any writer holds it.
    sem_wait(&wrt);
    
    // --- Critical Section: Writing ---
    cnt = cnt * 2;
    printf("Writer %d modified count to %d\n", (*((int *)wno)), cnt);
    // --- Critical Section End ---
    
    // 2. RELEASE MAIN LOCK: Signals that the writer is finished.
    sem_post(&wrt);
    return NULL;
}

// --- Reader Thread Function (Gives Priority to Readers) ---
void *reader(void *rno)
{   
    // --- Critical Section 1: Entering Reader Count ---
    pthread_mutex_lock(&mutex);
    numreader++;
    
    // 1. Logic Check: If this is the FIRST reader (numreader == 1)
    if (numreader == 1) {
        // This reader acquires the 'wrt' semaphore, effectively blocking all writers.
        sem_wait(&wrt);
    }
    pthread_mutex_unlock(&mutex);
    // --- Critical Section 1 End ---
    
    // --- Reading Section (Concurrent Access) ---
    // Readers are allowed to proceed simultaneously here. Writers are blocked by 'wrt'.
    printf("Reader %d: read count as %d\n", *((int *)rno), cnt);
    // --- Reading Section End ---
    
    // --- Critical Section 2: Exiting Reader Count ---
    pthread_mutex_lock(&mutex);
    numreader--;
    
    // 2. Logic Check: If this is the LAST reader leaving (numreader == 0)
    if (numreader == 0) {
        // The last reader releases the 'wrt' semaphore, allowing a waiting writer to proceed.
        sem_post(&wrt);
    }
    pthread_mutex_unlock(&mutex);
    // --- Critical Section 2 End ---
    
    return NULL;
}

// --- Main Program ---
int main()
{   
    pthread_t read[10], write[5]; // Declare 10 readers and 5 writers
    
    // The shared array 'a' provides unique IDs (1, 2, 3...) to the threads
    int a[10] = {1,2,3,4,5,6,7,8,9,10}; 

    // 1. Initialize Mutex: Protects numreader
    pthread_mutex_init(&mutex, NULL);

    // 2. Initialize Semaphore: Controls writing/blocking writers (Binary Semaphore, initial value 1)
    sem_init(&wrt, 0, 1);
    
    // Create 10 reader threads
    for (int i = 0; i < 10; i++) {
        pthread_create(&read[i], NULL, reader, (void *)&a[i]);
    }

    // Create 5 writer threads
    for (int i = 0; i < 5; i++) {
        pthread_create(&write[i], NULL, writer, (void *)&a[i]);
    }

    // Wait for all reader threads to finish
    for (int i = 0; i < 10; i++) {
        pthread_join(read[i], NULL);
    }

    // Wait for all writer threads to finish
    for (int i = 0; i < 5; i++) {
        pthread_join(write[i], NULL);
    }

    // --- Cleanup ---
    pthread_mutex_destroy(&mutex);
    sem_destroy(&wrt);

    return 0;
}
   
// FILE: producer_consumer_simple.c
// DESCRIPTION: Solves the Producer-Consumer problem using pthreads, a MUTEX, 
// and two counting semaphores (empty and full).
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h> // Include time for srand()

#define BUFFER_SIZE 5    // Size of the shared buffer
#define MAX_ITEMS 10     // Total number of items to produce/consume

// Shared resources
int buffer[BUFFER_SIZE];
int in = 0;   // Index for producer (next position to write)
int out = 0;  // Index for consumer (next position to read)

// Synchronization primitives
pthread_mutex_t mutex; // FIXED: Changed type from sem_t to pthread_mutex_t
sem_t full;            // Counting semaphore for full slots (initial value 0)
sem_t empty;           // Counting semaphore for empty slots (initial value BUFFER_SIZE)

// Function for the Producer Thread
void* producer(void* arg) {
    int item;
    
    for(int i = 0; i < MAX_ITEMS; i++) {
        item = 100 + i; // Produce a unique item (100, 101, 102, ...)
        
        // 1. Wait for space (Wait on empty semaphore)
        sem_wait(&empty);
        
        // 2. Acquire MUTEX to access the critical section (buffer)
        pthread_mutex_lock(&mutex);        

        // --- Critical Section Start ---
        buffer[in] = item;
        printf("Producer: Inserted item %d at index %d\n", item, in);
        in = (in + 1) % BUFFER_SIZE;
        // --- Critical Section End ---

        // 3. Release MUTEX
        pthread_mutex_unlock(&mutex);        
        
        // 4. Signal that an item is available (Signal on full semaphore)
        sem_post(&full);         

        usleep(rand() % 100000); // Simulate time to produce
    }
    return NULL;
}

// Function for the Consumer Thread
void* consumer(void* arg) {
    int item;
    
    for(int i = 0; i < MAX_ITEMS; i++) {
        
        // 1. Wait for an item (Wait on full semaphore)
        sem_wait(&full);         
        
        // 2. Acquire MUTEX to access the critical section (buffer)
        pthread_mutex_lock(&mutex);        

        // --- Critical Section Start ---
        item = buffer[out];
        printf("Consumer: Removed item %d from index %d\n", item, out);
        out = (out + 1) % BUFFER_SIZE;
        // --- Critical Section End ---

        // 3. Release MUTEX
        pthread_mutex_unlock(&mutex);        
        
        // 4. Signal that a slot is empty (Signal on empty semaphore)
        sem_post(&empty);        

        usleep(rand() % 200000); // Simulate time to consume
    }
    return NULL;
}

int main() {
    pthread_t prod_thread, cons_thread;

    // Initialize random seed (good practice for rand())
    srand(time(NULL));

    // 1. Initialize Mutex
    pthread_mutex_init(&mutex, NULL);
    
    // 2. Initialize Counting Semaphores
    sem_init(&empty, 0, BUFFER_SIZE); // 0: Shared by threads, Initial value: 5 (empty slots)
    sem_init(&full, 0, 0);            // 0: Shared by threads, Initial value: 0 (full slots)
    
    printf("Starting Producer-Consumer (Buffer Size: %d, Total Items: %d)\n", BUFFER_SIZE, MAX_ITEMS);

    // Create threads
    pthread_create(&prod_thread, NULL, producer, NULL);
    pthread_create(&cons_thread, NULL, consumer, NULL);

    // Wait for threads to finish
    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    // Destroy synchronization primitives
    pthread_mutex_destroy(&mutex); // FIXED: Correct destroy function for pthread_mutex_t
    sem_destroy(&empty);
    sem_destroy(&full);

    printf("\nSimulation finished successfully.\n");
    return 0;
}
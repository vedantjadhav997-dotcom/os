// FILE: producer_consumer_multi.c
// DESCRIPTION: Solves the Bounded-Buffer Producer-Consumer Problem using multiple 
// threads, counting semaphores for flow control, and a mutex for mutual exclusion.
#include <pthread.h>
#include <semaphore.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h> // For sleep/usleep (optional, used for simulation)

// --- Configuration ---
#define MaxItems 5      // Max items each producer/consumer thread will handle
#define BufferSize 5    // Size of the shared circular buffer

// --- Shared Resources ---
int in = 0;             // Index where the producer places the next item
int out = 0;            // Index where the consumer takes the next item
int buffer[BufferSize]; // The shared buffer (circular queue)

// --- Synchronization Primitives ---
sem_t empty;            // COUNTING SEMAPHORE: Tracks available empty slots (Initial value: BufferSize)
sem_t full;             // COUNTING SEMAPHORE: Tracks available full slots (items) (Initial value: 0)
pthread_mutex_t mutex;  // MUTEX: Ensures mutual exclusion when accessing shared variables (buffer, in, out)

// --- Producer Thread Function ---
void *producer(void * pno){
    // pno points to the producer ID (1, 2, 3, etc.)
    int item = 0;
    int producer_id = *((int *)pno);

    // Each producer runs MaxItems times
    for(int i = 0 ; i < MaxItems ; i++){
        item = rand(); // 1. Produce the item (outside the critical section)

        // 2. WAIT FOR SPACE: Decrement 'empty'. Blocks if buffer is full (empty == 0).
        //    Prevents buffer overflow.
        sem_wait(&empty);

        // 3. ACQUIRE LOCK: Enter the Critical Section to safely access the shared buffer indices.
        pthread_mutex_lock(&mutex);

        // --- Critical Section Start ---
        buffer[in] = item; // Store the item in the buffer
        printf("Producer %d: Inserted Item %d at index %d\n", producer_id, buffer[in], in);
        in = (in + 1) % BufferSize; // Move index circularly
        // --- Critical Section End ---

        // 4. RELEASE LOCK: Exit the Critical Section.
        pthread_mutex_unlock(&mutex);

        // 5. SIGNAL ITEM: Increment 'full'. Signals Consumer that an item is ready.
        sem_post(&full);
        
        usleep(100000); // Simulate production time (0.1 seconds)
    }
    return NULL;
}

// --- Consumer Thread Function ---
void *consumer(void * cno){
    // cno points to the consumer ID (1, 2, 3, etc.)
    int item = 0;
    int consumer_id = *((int *)cno);

    // Each consumer runs MaxItems times
    for(int i = 0 ; i < MaxItems ; i++){
        
        // 1. WAIT FOR ITEM: Decrement 'full'. Blocks if buffer is empty (full == 0).
        //    Prevents buffer underflow.
        sem_wait(&full);

        // 2. ACQUIRE LOCK: Enter the Critical Section to safely access the shared buffer indices.
        pthread_mutex_lock(&mutex);

        // --- Critical Section Start ---
        item = buffer[out]; // Retrieve the item from the buffer
        printf("Consumer %d: Removed Item %d from index %d\n", consumer_id, item, out);
        out = (out + 1) % BufferSize; // Move index circularly
        // --- Critical Section End ---

        // 3. RELEASE LOCK: Exit the Critical Section.
        pthread_mutex_unlock(&mutex);

        // 4. SIGNAL SPACE: Increment 'empty'. Signals Producer that a slot is free.
        sem_post(&empty);
        
        usleep(150000); // Simulate consumption time (0.15 seconds)
    }
    return NULL;
}

// --- Main Program ---
int main(){
    pthread_t prod[5] , con[5]; // Arrays to hold 5 producer and 5 consumer threads
    
    // The cnt array provides unique IDs (1, 2, 3, 4, 5) for the threads
    int cnt[5] = {1 , 2 , 3 , 4 , 5}; 

    // 1. Initialize Mutex
    pthread_mutex_init(&mutex , NULL);

    // 2. Initialize Counting Semaphores
    sem_init(&empty , 0 , BufferSize); // Initial value = 5 (all slots are empty)
    sem_init(&full , 0 , 0);            // Initial value = 0 (no items are ready)

    printf("--- Starting Multi-Threaded Producer-Consumer (Buffer Size: %d) ---\n", BufferSize);
    
    // Create 5 producer threads
    for(int i = 0 ; i < 5 ; i++){
        pthread_create(&prod[i] , NULL , producer , (void *)&cnt[i]);
    }

    // Create 5 consumer threads
    for(int i = 0 ; i < 5 ; i++){
        pthread_create(&con[i] , NULL , consumer , (void *)&cnt[i]);
    }

    // Wait for all producer threads to finish
    for(int i = 0 ; i < 5 ; i++){
        pthread_join(prod[i] , NULL);
    }

    // Wait for all consumer threads to finish
    for(int i = 0 ; i < 5 ; i++){
        pthread_join(con[i] , NULL);
    }

    // --- Cleanup ---
    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);
    
    printf("\nAll threads finished. Synchronization tools destroyed.\n");

    return 0;
}
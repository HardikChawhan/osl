#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <process.h>

// Shared buffer
int buffer[5];
int in = 0;    // Producer index
int out = 0;   // Consumer index

// Only semaphores for synchronization
HANDLE empty_sem;    // Counts empty slots (initially 5)
HANDLE full_sem;     // Counts full slots (initially 0)
HANDLE buffer_sem;   // Binary semaphore for buffer access

#define BUFFER_SIZE 5
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2

// Producer function
unsigned __stdcall producer(void* arg) {
    int id = *(int*)arg;
    
    for (int i = 0; i < 3; i++) {
        // Wait for empty slot
        WaitForSingleObject(empty_sem, INFINITE);
        
        // Get buffer access
        WaitForSingleObject(buffer_sem, INFINITE);
        
        // Produce item
        int item = id * 10 + i + 1;
        buffer[in] = item;
        in = (in + 1) % BUFFER_SIZE;
        printf("Producer %d produced: %d\n", id, item);
        
        // Release buffer access
        ReleaseSemaphore(buffer_sem, 1, NULL);
        
        // Signal full slot available
        ReleaseSemaphore(full_sem, 1, NULL);
        
        Sleep(500); // Simulate production time
    }
    
    return 0;
}

// Consumer function
unsigned __stdcall consumer(void* arg) {
    int id = *(int*)arg;
    
    for (int i = 0; i < 3; i++) {
        // Wait for full slot
        WaitForSingleObject(full_sem, INFINITE);
        
        // Get buffer access
        WaitForSingleObject(buffer_sem, INFINITE);
        
        // Consume item
        int item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        printf("Consumer %d consumed: %d\n", id, item);
        
        // Release buffer access
        ReleaseSemaphore(buffer_sem, 1, NULL);
        
        // Signal empty slot available
        ReleaseSemaphore(empty_sem, 1, NULL);
        
        Sleep(700); // Simulate consumption time
    }
    
    return 0;
}

int main() {
    // Initialize semaphores
    empty_sem = CreateSemaphore(NULL, BUFFER_SIZE, BUFFER_SIZE, NULL);  // 5 empty slots
    full_sem = CreateSemaphore(NULL, 0, BUFFER_SIZE, NULL);             // 0 full slots
    buffer_sem = CreateSemaphore(NULL, 1, 1, NULL);                     // Binary semaphore
    
    printf("=== Producer-Consumer with SEMAPHORES ONLY ===\n");
    printf("Buffer size: %d\n", BUFFER_SIZE);
    printf("Empty slots: %d, Full slots: 0\n\n", BUFFER_SIZE);
    
    // Create threads
    HANDLE producers[NUM_PRODUCERS];
    HANDLE consumers[NUM_CONSUMERS];
    int producer_ids[NUM_PRODUCERS] = {1, 2};
    int consumer_ids[NUM_CONSUMERS] = {1, 2};
    
    // Start producer threads
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        producers[i] = (HANDLE)_beginthreadex(NULL, 0, producer, &producer_ids[i], 0, NULL);
    }
    
    // Start consumer threads
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        consumers[i] = (HANDLE)_beginthreadex(NULL, 0, consumer, &consumer_ids[i], 0, NULL);
    }
    
    // Wait for all threads
    WaitForMultipleObjects(NUM_PRODUCERS, producers, TRUE, INFINITE);
    WaitForMultipleObjects(NUM_CONSUMERS, consumers, TRUE, INFINITE);
    
    printf("\nAll operations completed!\n");
    
    // Cleanup
    for (int i = 0; i < NUM_PRODUCERS; i++) CloseHandle(producers[i]);
    for (int i = 0; i < NUM_CONSUMERS; i++) CloseHandle(consumers[i]);
    CloseHandle(empty_sem);
    CloseHandle(full_sem);
    CloseHandle(buffer_sem);
    
    return 0;
}
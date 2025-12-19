#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <process.h>

// Shared buffer
int buffer[5];
int in = 0;    // Producer index
int out = 0;   // Consumer index
int count = 0; // Number of items in buffer

// Only mutexes for synchronization
HANDLE buffer_mutex;     // Controls access to buffer
HANDLE count_mutex;      // Controls access to count variable

#define BUFFER_SIZE 5
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2

// Producer function
unsigned __stdcall producer(void* arg) {
    int id = *(int*)arg;
    
    for (int i = 0; i < 3; i++) {
        // Wait if buffer is full
        while (1) {
            WaitForSingleObject(count_mutex, INFINITE);
            if (count < BUFFER_SIZE) {
                break;
            }
            ReleaseMutex(count_mutex);
            Sleep(100); // Wait and try again
        }
        
        // Produce item
        WaitForSingleObject(buffer_mutex, INFINITE);
        int item = id * 10 + i + 1;
        buffer[in] = item;
        in = (in + 1) % BUFFER_SIZE;
        printf("Producer %d produced: %d\n", id, item);
        ReleaseMutex(buffer_mutex);
        
        // Update count
        count++;
        ReleaseMutex(count_mutex);
        
        Sleep(500); // Simulate production time
    }
    
    return 0;
}

// Consumer function
unsigned __stdcall consumer(void* arg) {
    int id = *(int*)arg;
    
    for (int i = 0; i < 3; i++) {
        // Wait if buffer is empty
        while (1) {
            WaitForSingleObject(count_mutex, INFINITE);
            if (count > 0) {
                break;
            }
            ReleaseMutex(count_mutex);
            Sleep(100); // Wait and try again
        }
        
        // Consume item
        WaitForSingleObject(buffer_mutex, INFINITE);
        int item = buffer[out];
        out = (out + 1) % BUFFER_SIZE;
        printf("Consumer %d consumed: %d\n", id, item);
        ReleaseMutex(buffer_mutex);
        
        // Update count
        count--;
        ReleaseMutex(count_mutex);
        
        Sleep(700); // Simulate consumption time
    }
    
    return 0;
}

int main() {
    // Initialize mutexes
    buffer_mutex = CreateMutex(NULL, FALSE, NULL);
    count_mutex = CreateMutex(NULL, FALSE, NULL);
    
    printf("=== Producer-Consumer with MUTEX ONLY ===\n");
    printf("Buffer size: %d\n\n", BUFFER_SIZE);
    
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
    printf("Final buffer count: %d\n", count);
    
    // Cleanup
    for (int i = 0; i < NUM_PRODUCERS; i++) CloseHandle(producers[i]);
    for (int i = 0; i < NUM_CONSUMERS; i++) CloseHandle(consumers[i]);
    CloseHandle(buffer_mutex);
    CloseHandle(count_mutex);
    
    return 0;
}
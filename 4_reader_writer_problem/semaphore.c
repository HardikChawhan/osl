#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <process.h>

// Shared variable
int shared_data = 0;

// Only semaphores for synchronization
HANDLE read_sem;         // Counting semaphore - allows up to 3 concurrent readers
HANDLE writer_mutex;      // Mutex for writers (exclusive access)

#define NUM_READERS 5
#define NUM_WRITERS 2
#define MAX_READERS 3        // Maximum concurrent readers allowed


// Reader function
unsigned __stdcall reader(void* arg) {
    int id = *(int*)arg;
    
    // Entry: Get reading permission (counting semaphore)
    WaitForSingleObject(read_sem, INFINITE);
    
    // Reading shared data
    printf("Reader %d reading: %d\n", id, shared_data);
    Sleep(1000);  // Simulate reading
    
    // Exit: Release reading permission
    ReleaseSemaphore(read_sem, 1, NULL);
    
    return 0;
}

// Writer function
unsigned __stdcall writer(void* arg) {
    int id = *(int*)arg;

    WaitForSingleObject(writer_mutex, INFINITE);

    // Block readers by grabbing all 3 slots
    for (int i = 0; i < MAX_READERS; i++) {
        WaitForSingleObject(read_sem, INFINITE);
    }

    shared_data = id * 10;
    printf("Writer %d wrote: %d (EXCLUSIVE ACCESS)\n", id, shared_data);
    Sleep(1000);

    ReleaseSemaphore(read_sem, MAX_READERS, NULL);
    ReleaseMutex(writer_mutex);

    return 0;
}


int main() {
    // Initialize counting semaphore
    read_sem = CreateSemaphore(NULL, MAX_READERS, MAX_READERS, NULL);  // 3 readers max
    writer_mutex = CreateMutex(NULL, FALSE, NULL);

    
    printf("=== Readers-Writers with COUNTING SEMAPHORES ===\n");
    printf("Max concurrent readers: %d\n", MAX_READERS);
    printf("Initial shared_data: %d\n\n", shared_data);
    
    // Create threads
    HANDLE readers[NUM_READERS];
    HANDLE writers[NUM_WRITERS];
    int reader_ids[NUM_READERS] = {1, 2, 3, 4, 5};
    int writer_ids[NUM_WRITERS] = {1, 2};
    
    // Start reader threads
    for (int i = 0; i < NUM_READERS; i++) {
        readers[i] = (HANDLE)_beginthreadex(NULL, 0, reader, &reader_ids[i], 0, NULL);
        Sleep(200);  // Stagger thread creation
    }
    
    // Start writer threads  
    for (int i = 0; i < NUM_WRITERS; i++) {
        writers[i] = (HANDLE)_beginthreadex(NULL, 0, writer, &writer_ids[i], 0, NULL);
        Sleep(200);  // Stagger thread creation
    }
    
    // Wait for all threads
    WaitForMultipleObjects(NUM_READERS, readers, TRUE, INFINITE);
    WaitForMultipleObjects(NUM_WRITERS, writers, TRUE, INFINITE);
    
    printf("\nFinal shared_data: %d\n", shared_data);
    
    // Cleanup
    for (int i = 0; i < NUM_READERS; i++) CloseHandle(readers[i]);
    for (int i = 0; i < NUM_WRITERS; i++) CloseHandle(writers[i]);
    CloseHandle(read_sem);
    
    return 0;
}

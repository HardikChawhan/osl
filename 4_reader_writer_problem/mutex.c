#include <stdio.h>
#include <windows.h>
#include <process.h>

int shared_data = 0;       // Shared resource
int reader_count = 0;      // Number of active readers

HANDLE rw_mutex;           // Controls access to shared_data (writers or first/last reader)
HANDLE count_mutex;        // Protects reader_count

#define NUM_READERS 3
#define NUM_WRITERS 2

// Reader thread
unsigned __stdcall reader(void* arg) {
    int id = *(int*)arg;

    // Entry section
    WaitForSingleObject(count_mutex, INFINITE);
    reader_count++;
    if (reader_count == 1) {
        WaitForSingleObject(rw_mutex, INFINITE);  // First reader locks writers out
    }
    ReleaseMutex(count_mutex);

    // Critical section (reading)
    printf("Reader %d reads: %d\n", id, shared_data);
    Sleep(500);

    // Exit section
    WaitForSingleObject(count_mutex, INFINITE);
    reader_count--;
    if (reader_count == 0) {
        ReleaseMutex(rw_mutex);  // Last reader allows writers
    }
    ReleaseMutex(count_mutex);

    return 0;
}

// Writer thread
unsigned __stdcall writer(void* arg) {
    int id = *(int*)arg;

    // Exclusive access
    WaitForSingleObject(rw_mutex, INFINITE);

    shared_data = id * 10;   // Update shared data
    printf("Writer %d wrote: %d\n", id, shared_data);
    Sleep(500);

    ReleaseMutex(rw_mutex);

    return 0;
}

int main() {
    rw_mutex = CreateMutex(NULL, FALSE, NULL);
    count_mutex = CreateMutex(NULL, FALSE, NULL);

    HANDLE readers[NUM_READERS], writers[NUM_WRITERS];
    int reader_ids[NUM_READERS] = {1, 2, 3};
    int writer_ids[NUM_WRITERS] = {1, 2};

    printf("=== Simplified Readers-Writers ===\n");
    printf("Initial shared_data: %d\n\n", shared_data);

    // Start writer threads first
    for (int i = 0; i < NUM_WRITERS; i++) {
        writers[i] = (HANDLE)_beginthreadex(NULL, 0, writer, &writer_ids[i], 0, NULL);
    }

    Sleep(500); // Let writers update first

    // Start reader threads
    for (int i = 0; i < NUM_READERS; i++) {
        readers[i] = (HANDLE)_beginthreadex(NULL, 0, reader, &reader_ids[i], 0, NULL);
    }

    // Wait for all
    WaitForMultipleObjects(NUM_WRITERS, writers, TRUE, INFINITE);
    WaitForMultipleObjects(NUM_READERS, readers, TRUE, INFINITE);

    printf("\nFinal shared_data: %d\n", shared_data);

    // Cleanup
    for (int i = 0; i < NUM_READERS; i++) CloseHandle(readers[i]);
    for (int i = 0; i < NUM_WRITERS; i++) CloseHandle(writers[i]);
    CloseHandle(rw_mutex);
    CloseHandle(count_mutex);

    return 0;
}

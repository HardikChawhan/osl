#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <process.h>

#define NUM_PHILOSOPHERS 5

// Shared resources - forks (mutexes)
HANDLE forks[NUM_PHILOSOPHERS];

// Philosopher states for display
char* states[NUM_PHILOSOPHERS] = {"THINKING", "THINKING", "THINKING", "THINKING", "THINKING"};
HANDLE print_mutex;  // For synchronized printing

// Philosopher function
unsigned __stdcall philosopher(void* arg) {
    int id = *(int*)arg;
    int left_fork = id;
    int right_fork = (id + 1) % NUM_PHILOSOPHERS;
    
    for (int i = 0; i < 3; i++) {  // Each philosopher eats 3 times
        // THINKING
        WaitForSingleObject(print_mutex, INFINITE);
        states[id] = "THINKING";
        printf("Philosopher %d is THINKING\n", id);
        ReleaseMutex(print_mutex);
        Sleep(1000 + rand() % 1000);  // Think for 1-2 seconds
        
        // HUNGRY - try to pick up forks
        WaitForSingleObject(print_mutex, INFINITE);
        states[id] = "HUNGRY";
        printf("Philosopher %d is HUNGRY - trying to pick up forks %d and %d\n", 
               id, left_fork, right_fork);
        ReleaseMutex(print_mutex);
        
        // Deadlock prevention: Last philosopher picks up forks in reverse order
        if (id == NUM_PHILOSOPHERS - 1) {
            // Pick up right fork first, then left fork
            WaitForSingleObject(forks[right_fork], INFINITE);
            WaitForSingleObject(print_mutex, INFINITE);
            printf("Philosopher %d picked up right fork %d\n", id, right_fork);
            ReleaseMutex(print_mutex);
            
            WaitForSingleObject(forks[left_fork], INFINITE);
            WaitForSingleObject(print_mutex, INFINITE);
            printf("Philosopher %d picked up left fork %d\n", id, left_fork);
            ReleaseMutex(print_mutex);
        } else {
            // Pick up left fork first, then right fork
            WaitForSingleObject(forks[left_fork], INFINITE);
            WaitForSingleObject(print_mutex, INFINITE);
            printf("Philosopher %d picked up left fork %d\n", id, left_fork);
            ReleaseMutex(print_mutex);
            
            WaitForSingleObject(forks[right_fork], INFINITE);
            WaitForSingleObject(print_mutex, INFINITE);
            printf("Philosopher %d picked up right fork %d\n", id, right_fork);
            ReleaseMutex(print_mutex);
        }
        
        // EATING
        WaitForSingleObject(print_mutex, INFINITE);
        states[id] = "EATING";
        printf("Philosopher %d is EATING (meal %d/3)\n", id, i + 1);
        ReleaseMutex(print_mutex);
        Sleep(1500 + rand() % 1000);  // Eat for 1.5-2.5 seconds
        
        // Put down forks (in reverse order of pickup for last philosopher)
        if (id == NUM_PHILOSOPHERS - 1) {
            ReleaseMutex(forks[left_fork]);
            WaitForSingleObject(print_mutex, INFINITE);
            printf("Philosopher %d put down left fork %d\n", id, left_fork);
            ReleaseMutex(print_mutex);
            
            ReleaseMutex(forks[right_fork]);
            WaitForSingleObject(print_mutex, INFINITE);
            printf("Philosopher %d put down right fork %d\n", id, right_fork);
            ReleaseMutex(print_mutex);
        } else {
            ReleaseMutex(forks[right_fork]);
            WaitForSingleObject(print_mutex, INFINITE);
            printf("Philosopher %d put down right fork %d\n", id, right_fork);
            ReleaseMutex(print_mutex);
            
            ReleaseMutex(forks[left_fork]);
            WaitForSingleObject(print_mutex, INFINITE);
            printf("Philosopher %d put down left fork %d\n", id, left_fork);
            ReleaseMutex(print_mutex);
        }
        
        WaitForSingleObject(print_mutex, INFINITE);
        printf("Philosopher %d finished meal %d/3\n\n", id, i + 1);
        ReleaseMutex(print_mutex);
    }
    
    WaitForSingleObject(print_mutex, INFINITE);
    states[id] = "FINISHED";
    printf("*** Philosopher %d has FINISHED all meals ***\n", id);
    ReleaseMutex(print_mutex);
    
    return 0;
}

// Function to print current state of all philosophers
void print_table_state() {
    WaitForSingleObject(print_mutex, INFINITE);
    printf("\n=== DINING TABLE STATE ===\n");
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        printf("Philosopher %d: %s\n", i, states[i]);
    }
    printf("==========================\n\n");
    ReleaseMutex(print_mutex);
}

int main() {
    srand(GetTickCount());  // Initialize random seed
    
    // Initialize mutexes for forks
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        forks[i] = CreateMutex(NULL, FALSE, NULL);
    }
    print_mutex = CreateMutex(NULL, FALSE, NULL);
    
    printf("=== DINING PHILOSOPHERS PROBLEM ===\n");
    printf("Number of philosophers: %d\n", NUM_PHILOSOPHERS);
    printf("Each philosopher will eat 3 meals\n");
    printf("Forks are shared between adjacent philosophers\n\n");
    
    // Create philosopher threads
    HANDLE philosophers[NUM_PHILOSOPHERS];
    int philosopher_ids[NUM_PHILOSOPHERS];
    
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        philosopher_ids[i] = i;
        philosophers[i] = (HANDLE)_beginthreadex(NULL, 0, philosopher, 
                                               &philosopher_ids[i], 0, NULL);
    }
    
    // Print initial state
    print_table_state();
    
    // Periodically show table state
    for (int i = 0; i < 10; i++) {
        Sleep(3000);  // Wait 3 seconds
        print_table_state();
    }
    
    // Wait for all philosophers to finish
    WaitForMultipleObjects(NUM_PHILOSOPHERS, philosophers, TRUE, INFINITE);
    
    printf("\n=== ALL PHILOSOPHERS HAVE FINISHED DINING ===\n");
    print_table_state();
    
    // Cleanup
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        CloseHandle(philosophers[i]);
        CloseHandle(forks[i]);
    }
    CloseHandle(print_mutex);
    
    return 0;
}
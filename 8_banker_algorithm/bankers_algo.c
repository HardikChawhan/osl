#include <stdio.h>
#include <stdbool.h>

#define NUM_PROCESSES 5
#define NUM_RESOURCES 3

// Global variables
int available[NUM_RESOURCES];           // Available resources
int maximum[NUM_PROCESSES][NUM_RESOURCES];   // Maximum demand of each process
int allocation[NUM_PROCESSES][NUM_RESOURCES]; // Currently allocated resources
int need[NUM_PROCESSES][NUM_RESOURCES];      // Remaining need of each process

// Function to calculate need matrix
void calculate_need() {
    for (int i = 0; i < NUM_PROCESSES; i++) {
        for (int j = 0; j < NUM_RESOURCES; j++) {
            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }
}

// Function to check if system is in safe state
bool is_safe() {
    int work[NUM_RESOURCES];
    bool finish[NUM_PROCESSES] = {false};
    int safe_sequence[NUM_PROCESSES];
    int count = 0;
    
    // Initialize work = available
    for (int i = 0; i < NUM_RESOURCES; i++) {
        work[i] = available[i];
    }
    
    // Find a safe sequence
    while (count < NUM_PROCESSES) {
        bool found = false;
        
        for (int p = 0; p < NUM_PROCESSES; p++) {
            if (!finish[p]) {
                // Check if need[p] <= work
                bool can_allocate = true;
                for (int r = 0; r < NUM_RESOURCES; r++) {
                    if (need[p][r] > work[r]) {
                        can_allocate = false;
                        break;
                    }
                }
                
                if (can_allocate) {
                    // Process p can finish
                    for (int r = 0; r < NUM_RESOURCES; r++) {
                        work[r] += allocation[p][r];
                    }
                    safe_sequence[count++] = p;
                    finish[p] = true;
                    found = true;
                    printf("Process P%d can finish. Work = [%d, %d, %d]\n", 
                           p, work[0], work[1], work[2]);
                }
            }
        }
        
        if (!found) {
            printf("\nSystem is NOT in safe state (Deadlock possible!)\n");
            return false;
        }
    }
    
    // Safe sequence found
    printf("\nSystem is in SAFE state!\n");
    printf("Safe sequence: ");
    for (int i = 0; i < NUM_PROCESSES; i++) {
        printf("P%d ", safe_sequence[i]);
    }
    printf("\n");
    return true;
}

// Function to print current state
void print_state() {
    printf("\n========== CURRENT STATE ==========\n");
    
    printf("\nAvailable Resources: [%d, %d, %d]\n", 
           available[0], available[1], available[2]);
    
    printf("\nAllocation Matrix:\n");
    printf("Process\tA\tB\tC\n");
    for (int i = 0; i < NUM_PROCESSES; i++) {
        printf("P%d\t%d\t%d\t%d\n", i, 
               allocation[i][0], allocation[i][1], allocation[i][2]);
    }
    
    printf("\nMaximum Matrix:\n");
    printf("Process\tA\tB\tC\n");
    for (int i = 0; i < NUM_PROCESSES; i++) {
        printf("P%d\t%d\t%d\t%d\n", i, 
               maximum[i][0], maximum[i][1], maximum[i][2]);
    }
    
    printf("\nNeed Matrix:\n");
    printf("Process\tA\tB\tC\n");
    for (int i = 0; i < NUM_PROCESSES; i++) {
        printf("P%d\t%d\t%d\t%d\n", i, 
               need[i][0], need[i][1], need[i][2]);
    }
    printf("===================================\n\n");
}

// Function to request resources
bool request_resources(int process, int request[]) {
    printf("\nProcess P%d requesting: [%d, %d, %d]\n", 
           process, request[0], request[1], request[2]);
    
    // Step 1: Check if request <= need
    for (int i = 0; i < NUM_RESOURCES; i++) {
        if (request[i] > need[process][i]) {
            printf("Error: Request exceeds maximum claim!\n");
            return false;
        }
    }
    
    // Step 2: Check if request <= available
    for (int i = 0; i < NUM_RESOURCES; i++) {
        if (request[i] > available[i]) {
            printf("Process P%d must wait. Resources not available.\n", process);
            return false;
        }
    }
    
    // Step 3: Pretend to allocate (test for safety)
    for (int i = 0; i < NUM_RESOURCES; i++) {
        available[i] -= request[i];
        allocation[process][i] += request[i];
        need[process][i] -= request[i];
    }
    
    // Step 4: Check if safe
    printf("\nChecking safety after allocation...\n");
    if (is_safe()) {
        printf("\nRequest GRANTED to P%d\n", process);
        return true;
    } else {
        // Rollback
        for (int i = 0; i < NUM_RESOURCES; i++) {
            available[i] += request[i];
            allocation[process][i] -= request[i];
            need[process][i] += request[i];
        }
        printf("\nRequest DENIED to P%d (would cause unsafe state)\n", process);
        return false;
    }
}

int main() {
    printf("======================================\n");
    printf("   BANKER'S ALGORITHM FOR DEADLOCK AVOIDANCE\n");
    printf("======================================\n");
    
    // Initialize available resources [A, B, C]
    available[0] = 3;
    available[1] = 3;
    available[2] = 2;
    
    // Initialize allocation matrix
    int alloc[NUM_PROCESSES][NUM_RESOURCES] = {
        {0, 1, 0},  // P0
        {2, 0, 0},  // P1
        {3, 0, 2},  // P2
        {2, 1, 1},  // P3
        {0, 0, 2}   // P4
    };
    
    // Initialize maximum matrix
    int max[NUM_PROCESSES][NUM_RESOURCES] = {
        {7, 5, 3},  // P0
        {3, 2, 2},  // P1
        {9, 0, 2},  // P2
        {2, 2, 2},  // P3
        {4, 3, 3}   // P4
    };
    
    // Copy to global arrays
    for (int i = 0; i < NUM_PROCESSES; i++) {
        for (int j = 0; j < NUM_RESOURCES; j++) {
            allocation[i][j] = alloc[i][j];
            maximum[i][j] = max[i][j];
        }
    }
    
    // Calculate need matrix
    calculate_need();
    
    // Print initial state
    print_state();
    
    // Check if initial state is safe
    printf("=== CHECKING INITIAL STATE SAFETY ===\n");
    is_safe();
    
    // Example: Process P1 requests [1, 0, 2]
    printf("\n\n=== TEST CASE 1 ===\n");
    int request1[NUM_RESOURCES] = {1, 0, 2};
    request_resources(1, request1);
    print_state();
    
    // Example: Process P4 requests [3, 3, 0]
    printf("\n\n=== TEST CASE 2 ===\n");
    int request2[NUM_RESOURCES] = {3, 3, 0};
    request_resources(4, request2);
    print_state();
    
    // Example: Process P0 requests [0, 2, 0]
    printf("\n\n=== TEST CASE 3 ===\n");
    int request3[NUM_RESOURCES] = {0, 2, 0};
    request_resources(0, request3);
    print_state();
    
    // Final safety check and safe sequence
    printf("\n=== FINAL STATE SAFETY CHECK ===\n");
    printf("Checking if system is in safe state...\n\n");
    is_safe();
    
    printf("\n=== BANKER'S ALGORITHM COMPLETED ===\n");
    
    return 0;
}
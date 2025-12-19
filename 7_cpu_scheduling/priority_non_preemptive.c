#include <stdio.h>
#include <stdlib.h>

struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int finish_time;
    int turnaround_time;
    int waiting_time;
    int completed;
};

void calculateTimes(struct Process processes[], int n) {
    int current_time = 0;
    int completed_count = 0;
    int execution_order[n];
    int order_index = 0;
    
    while (completed_count < n) {
        int highest_priority_job = -1;
        int highest_priority = 999999;
        
        // Find the highest priority job that has arrived and not completed
        // Lower priority number means higher priority
        for (int i = 0; i < n; i++) {
            if (!processes[i].completed && 
                processes[i].arrival_time <= current_time && 
                processes[i].priority < highest_priority) {
                highest_priority = processes[i].priority;
                highest_priority_job = i;
            }
        }
        
        if (highest_priority_job == -1) {
            // No process available, advance time
            current_time++;
        } else {
            // Execute the highest priority job
            execution_order[order_index++] = highest_priority_job;
            current_time += processes[highest_priority_job].burst_time;
            processes[highest_priority_job].finish_time = current_time;
            processes[highest_priority_job].turnaround_time = processes[highest_priority_job].finish_time - processes[highest_priority_job].arrival_time;
            processes[highest_priority_job].waiting_time = processes[highest_priority_job].turnaround_time - processes[highest_priority_job].burst_time;
            processes[highest_priority_job].completed = 1;
            completed_count++;
        }
    }
    
    // Display Gantt Chart
    printf("\n=== GANTT CHART ===\n");
    printf("|");
    for (int i = 0; i < n; i++) {
        printf(" P%d |", processes[execution_order[i]].pid);
    }
    printf("\n");
    
    int time = 0;
    printf("0");
    for (int i = 0; i < n; i++) {
        int idx = execution_order[i];
        if (time < processes[idx].arrival_time) {
            time = processes[idx].arrival_time;
        }
        time += processes[idx].burst_time;
        printf("    %d", time);
    }
    printf("\n");
}

void displayTable(struct Process processes[], int n) {
    printf("\n=== PROCESS TABLE ===\n");
    printf("PID\tArrival\tBurst\tPriority\tFinish\tTurnaround\tWaiting\n");
    printf("------------------------------------------------------------------------\n");
    
    float total_turnaround = 0, total_waiting = 0;
    
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t\t%d\t%d\t\t%d\n", 
               processes[i].pid, 
               processes[i].arrival_time,
               processes[i].burst_time,
               processes[i].priority,
               processes[i].finish_time,
               processes[i].turnaround_time,
               processes[i].waiting_time);
        
        total_turnaround += processes[i].turnaround_time;
        total_waiting += processes[i].waiting_time;
    }
    
    printf("------------------------------------------------------------------------\n");
    printf("Average Turnaround Time: %.2f\n", total_turnaround / n);
    printf("Average Waiting Time: %.2f\n", total_waiting / n);
}

int main() {
    int n;
    
    printf("=== PRIORITY SCHEDULING (NON-PREEMPTIVE) ===\n");
    printf("Note: Lower priority number means higher priority\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);
    
    struct Process processes[n];
    
    for (int i = 0; i < n; i++) {
        printf("Enter details for Process %d:\n", i + 1);
        processes[i].pid = i + 1;
        printf("Arrival Time: ");
        scanf("%d", &processes[i].arrival_time);
        printf("Burst Time: ");
        scanf("%d", &processes[i].burst_time);
        printf("Priority (lower number = higher priority): ");
        scanf("%d", &processes[i].priority);
        processes[i].completed = 0;
    }
    
    // Calculate finish, turnaround, and waiting times
    calculateTimes(processes, n);
    
    // Display results
    displayTable(processes, n);
    
    return 0;
}
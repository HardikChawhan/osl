#include <stdio.h>
#include <stdlib.h>

struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int remaining_time;
    int finish_time;
    int turnaround_time;
    int waiting_time;
};

void calculateTimes(struct Process processes[], int n) {
    int current_time = 0;
    int completed_count = 0;
    int gantt[1000];
    int gantt_time[1000];
    int gantt_index = 0;
    
    printf("\n=== GANTT CHART ===\n");
    
    while (completed_count < n) {
        int highest_priority_job = -1;
        int highest_priority = 999999;
        
        // Find the process with highest priority that has arrived
        // Lower priority number means higher priority
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time && 
                processes[i].remaining_time > 0 && 
                processes[i].priority < highest_priority) {
                highest_priority = processes[i].priority;
                highest_priority_job = i;
            }
        }
        
        if (highest_priority_job == -1) {
            // No process available, advance time
            current_time++;
        } else {
            // Execute the highest priority job for 1 time unit
            gantt[gantt_index] = processes[highest_priority_job].pid;
            gantt_time[gantt_index] = current_time;
            gantt_index++;
            
            processes[highest_priority_job].remaining_time--;
            current_time++;
            
            // If process is completed
            if (processes[highest_priority_job].remaining_time == 0) {
                processes[highest_priority_job].finish_time = current_time;
                processes[highest_priority_job].turnaround_time = processes[highest_priority_job].finish_time - processes[highest_priority_job].arrival_time;
                processes[highest_priority_job].waiting_time = processes[highest_priority_job].turnaround_time - processes[highest_priority_job].burst_time;
                completed_count++;
            }
        }
    }
    
    // Display Gantt Chart (simplified version showing process switches)
    printf("|");
    int prev_process = -1;
    for (int i = 0; i < gantt_index; i++) {
        if (gantt[i] != prev_process) {
            printf(" P%d |", gantt[i]);
            prev_process = gantt[i];
        }
    }
    printf("\n");
    
    printf("0");
    prev_process = -1;
    int time_counter = 0;
    for (int i = 0; i < gantt_index; i++) {
        time_counter++;
        if (i == gantt_index - 1 || gantt[i] != gantt[i + 1]) {
            printf("    %d", time_counter);
        }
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
    
    printf("=== PRIORITY SCHEDULING (PREEMPTIVE) ===\n");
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
        processes[i].remaining_time = processes[i].burst_time;
    }
    
    // Calculate finish, turnaround, and waiting times
    calculateTimes(processes, n);
    
    // Display results
    displayTable(processes, n);
    
    return 0;
}
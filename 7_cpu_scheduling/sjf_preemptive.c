#include <stdio.h>
#include <stdlib.h>

struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int finish_time;
    int turnaround_time;
    int waiting_time;
    int started;
};

void calculateTimes(struct Process processes[], int n) {
    int current_time = 0;
    int completed_count = 0;
    int gantt[1000];
    int gantt_time[1000];
    int gantt_index = 0;
    
    printf("\n=== GANTT CHART ===\n");
    
    while (completed_count < n) {
        int shortest_job = -1;
        int min_remaining = 999999;
        
        // Find the process with shortest remaining time that has arrived
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time && 
                processes[i].remaining_time > 0 && 
                processes[i].remaining_time < min_remaining) {
                min_remaining = processes[i].remaining_time;
                shortest_job = i;
            }
        }
        
        if (shortest_job == -1) {
            // No process available, advance time
            current_time++;
        } else {
            // Execute the shortest job for 1 time unit
            gantt[gantt_index] = processes[shortest_job].pid;
            gantt_time[gantt_index] = current_time;
            gantt_index++;
            
            processes[shortest_job].remaining_time--;
            current_time++;
            
            // If process is completed
            if (processes[shortest_job].remaining_time == 0) {
                processes[shortest_job].finish_time = current_time;
                processes[shortest_job].turnaround_time = processes[shortest_job].finish_time - processes[shortest_job].arrival_time;
                processes[shortest_job].waiting_time = processes[shortest_job].turnaround_time - processes[shortest_job].burst_time;
                completed_count++;
            }
        }
    }
    
    // Display Gantt Chart (simplified version)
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
    for (int i = 0; i < gantt_index; i++) {
        if (gantt[i] != prev_process) {
            printf("    %d", gantt_time[i] + 1);
            prev_process = gantt[i];
        }
    }
    printf("\n");
}

void displayTable(struct Process processes[], int n) {
    printf("\n=== PROCESS TABLE ===\n");
    printf("PID\tArrival\tBurst\tFinish\tTurnaround\tWaiting\n");
    printf("------------------------------------------------------------\n");
    
    float total_turnaround = 0, total_waiting = 0;
    
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t\t%d\n", 
               processes[i].pid, 
               processes[i].arrival_time,
               processes[i].burst_time,
               processes[i].finish_time,
               processes[i].turnaround_time,
               processes[i].waiting_time);
        
        total_turnaround += processes[i].turnaround_time;
        total_waiting += processes[i].waiting_time;
    }
    
    printf("------------------------------------------------------------\n");
    printf("Average Turnaround Time: %.2f\n", total_turnaround / n);
    printf("Average Waiting Time: %.2f\n", total_waiting / n);
}

int main() {
    int n;
    
    printf("=== SHORTEST JOB FIRST (PREEMPTIVE) SCHEDULING ===\n");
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
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].started = 0;
    }
    
    // Calculate finish, turnaround, and waiting times
    calculateTimes(processes, n);
    
    // Display results
    displayTable(processes, n);
    
    return 0;
}
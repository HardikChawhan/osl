#include <stdio.h>
#include <stdlib.h>

struct Process {
    int pid;
    int arrival_time;
    int burst_time;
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
        int shortest_job = -1;
        int min_burst = 999999;
        
        // Find the shortest job that has arrived and not completed
        for (int i = 0; i < n; i++) {
            if (!processes[i].completed && 
                processes[i].arrival_time <= current_time && 
                processes[i].burst_time < min_burst) {
                min_burst = processes[i].burst_time;
                shortest_job = i;
            }
        }
        
        if (shortest_job == -1) {
            // No process available, advance time
            current_time++;
        } else {
            // Execute the shortest job
            execution_order[order_index++] = shortest_job;
            current_time += processes[shortest_job].burst_time;
            processes[shortest_job].finish_time = current_time;
            processes[shortest_job].turnaround_time = processes[shortest_job].finish_time - processes[shortest_job].arrival_time;
            processes[shortest_job].waiting_time = processes[shortest_job].turnaround_time - processes[shortest_job].burst_time;
            processes[shortest_job].completed = 1;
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
    
    printf("=== SHORTEST JOB FIRST (NON-PREEMPTIVE) SCHEDULING ===\n");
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
        processes[i].completed = 0;
    }
    
    // Calculate finish, turnaround, and waiting times
    calculateTimes(processes, n);
    
    // Display results
    displayTable(processes, n);
    
    return 0;
}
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
};

void calculateTimes(struct Process processes[], int n, int time_quantum) {
    int current_time = 0;
    int completed_count = 0;
    int queue[100];
    int front = 0, rear = 0;
    int visited[n];
    int gantt[1000];
    int gantt_time[1000];
    int gantt_index = 0;
    
    // Initialize visited array
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }
    
    // Add processes that arrive at time 0 to queue
    for (int i = 0; i < n; i++) {
        if (processes[i].arrival_time == 0) {
            queue[rear++] = i;
            visited[i] = 1;
        }
    }
    
    printf("\n=== GANTT CHART ===\n");
    
    while (completed_count < n) {
        if (front == rear) {
            // Queue is empty, advance time and add new arrivals
            current_time++;
            for (int i = 0; i < n; i++) {
                if (processes[i].arrival_time == current_time && !visited[i]) {
                    queue[rear++] = i;
                    visited[i] = 1;
                }
            }
            continue;
        }
        
        int current_process = queue[front++];
        
        // Execute process for time quantum or until completion
        int execution_time = (processes[current_process].remaining_time < time_quantum) ? 
                            processes[current_process].remaining_time : time_quantum;
        
        gantt[gantt_index] = processes[current_process].pid;
        gantt_time[gantt_index] = current_time;
        gantt_index++;
        
        processes[current_process].remaining_time -= execution_time;
        current_time += execution_time;
        
        // Add new arrivals to queue
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time && 
                processes[i].arrival_time > current_time - execution_time && 
                !visited[i]) {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
        
        // If process is completed
        if (processes[current_process].remaining_time == 0) {
            processes[current_process].finish_time = current_time;
            processes[current_process].turnaround_time = processes[current_process].finish_time - processes[current_process].arrival_time;
            processes[current_process].waiting_time = processes[current_process].turnaround_time - processes[current_process].burst_time;
            completed_count++;
        } else {
            // Add back to queue if not completed
            queue[rear++] = current_process;
        }
    }
    
    // Display Gantt Chart
    printf("|");
    for (int i = 0; i < gantt_index; i++) {
        printf(" P%d |", gantt[i]);
    }
    printf("\n");
    
    printf("0");
    for (int i = 0; i < gantt_index; i++) {
        printf("    %d", gantt_time[i] + time_quantum);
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
    int n, time_quantum;
    
    printf("=== ROUND ROBIN SCHEDULING ===\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);
    
    printf("Enter time quantum: ");
    scanf("%d", &time_quantum);
    
    struct Process processes[n];
    
    for (int i = 0; i < n; i++) {
        printf("Enter details for Process %d:\n", i + 1);
        processes[i].pid = i + 1;
        printf("Arrival Time: ");
        scanf("%d", &processes[i].arrival_time);
        printf("Burst Time: ");
        scanf("%d", &processes[i].burst_time);
        processes[i].remaining_time = processes[i].burst_time;
    }
    
    // Calculate finish, turnaround, and waiting times
    calculateTimes(processes, n, time_quantum);
    
    // Display results
    displayTable(processes, n);
    
    return 0;
}
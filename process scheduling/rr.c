#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct process{
    int pid;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int turnaround;
    int waiting;
};

int main(){
    int q, n;
    printf("\nEnter the time quantum: ");
    scanf("%d", &q);
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    struct process p[n];
    printf("\nFor each process, enter the following details:\n");
    for(int i = 0; i < n; i++){
        p[i].pid = i + 1;
        printf("\nProcess %d:\n", p[i].pid);
        printf("Arrival Time: ");
        scanf("%d", &p[i].arrival);
        printf("Burst Time: ");
        scanf("%d", &p[i].burst);
        p[i].remaining = p[i].burst;
    }

    for(int i = 0; i < n-1; i++)
        for(int j = 0; j < n-i-1; j++)
            if(p[j].arrival > p[j+1].arrival){
                struct process t = p[j]; p[j] = p[j+1]; p[j+1] = t;
            }

    int ready[500], front = 0, rear = 0;
    int time = 0, done = 0, next = 0;
    int order[500], timestamp[500], oidx = 0, tidx = 0;
    timestamp[tidx++] = 0;

    while(done < n){
        while(next < n && p[next].arrival <= time){
            ready[rear++] = next;
            next++;
        }

        if(front == rear){
            time = p[next].arrival;
            ready[rear++] = next;
            next++;
        }
        else{
            int selected = ready[front++];

            if(p[selected].remaining < q){
                time += p[selected].remaining;
                p[selected].remaining = 0;
            }
            else{
                time += q;
                p[selected].remaining -= q;
            }

            order[oidx++] = p[selected].pid;
            timestamp[tidx++] = time;

            while(next < n && p[next].arrival <= time){
                ready[rear++] = next;
                next++;
            }

            if(p[selected].remaining == 0){
                p[selected].completion = time;
                p[selected].turnaround = p[selected].completion - p[selected].arrival;
                p[selected].waiting = p[selected].turnaround - p[selected].burst;
                done++;
            }
            else ready[rear++] = selected;
        }
    }

    printf("\nExecution information (using RR):\n");
    printf("\nProcess\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n");
    for(int i = 0; i < n; i++){
        printf("P%d\t%d\t%d\t%d\t\t%d\t\t%d\n",
            p[i].pid, p[i].arrival, p[i].burst,
            p[i].completion, p[i].turnaround, p[i].waiting);
    }

    printf("\nGantt Chart:\n");
    for(int i = 0; i < oidx; i++){
        if(order[i] == -1) printf("|   X   ");
        else printf("|  P%d  ", order[i]);
    }
    printf("|\n");
    for(int i = 0; i < tidx; i++) printf("%d      ", timestamp[i]);
    printf("\n");

    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct process{
    int pid;
    int arrival;
    int burst;
    int priority;
    int completion;
    int turnaround;
    int waiting;
    int executed;
};

int main(){
    int n;
    printf("\nEnter number of processes: ");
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
        printf("Priority: ");
        scanf("%d", &p[i].priority);
        p[i].executed = 0;
    }

    int time = 0, done = 0;
    int order[2*n], timestamp[2*n+1], oidx = 0, tidx = 0;
    timestamp[tidx++] = 0;

    while(done < n){
        int top = INT_MAX, selected = -1;
        for(int i = 0; i < n; i++){
            if(p[i].arrival <= time && p[i].priority < top && !p[i].executed)
                selected = i, top = p[i].priority;
        }

        if(selected == -1){
            int first = INT_MAX;
            for(int i = 0; i < n; i++){
                if(p[i].arrival > time && p[i].arrival < first)
                    selected = i, first = p[i].arrival;
            }
            time = first;
            if(tidx == 1) timestamp[0] = time;
            else{ timestamp[tidx++] = time; order[oidx++] = -1; }
        }
        else{
            time += p[selected].burst;
            p[selected].completion = time;
            p[selected].turnaround = p[selected].completion - p[selected].arrival;
            p[selected].waiting = p[selected].turnaround - p[selected].burst;
            p[selected].executed = 1;
            timestamp[tidx++] = time;
            order[oidx++] = p[selected].pid;
            done++;
        }
    }

    printf("\nExecution information (using PRIORITY NP):\n");
    printf("\nProcess\tArrival\tBurst\tPriority\tCompletion\tTurnaround\tWaiting\n");
    for(int i = 0; i < n; i++){
        printf("P%d\t%d\t%d\t%d\t\t%d\t\t%d\t\t%d\n",
            p[i].pid, p[i].arrival, p[i].burst, p[i].priority,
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

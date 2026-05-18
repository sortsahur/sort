#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct process{
    int pid;
    int arrival;
    int burst;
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
        p[i].executed = 0;
    }

    int time = 0, done = 0;
    int order[2*n], timestamp[2*n+1], oidx = 0, tidx = 0;
    timestamp[tidx++] = 0;

    while(done < n){
        int selected = -1, shortest = INT_MAX;
        for(int i = 0; i < n; i++){
            if(p[i].arrival <= time && !p[i].executed){
                if(p[i].burst < shortest) selected = i, shortest = p[i].burst;
            }
        }

        if(selected == -1){
            int first = INT_MAX;
            for(int i = 0; i < n; i++){
                if(!p[i].executed){
                    if(p[i].arrival < first && p[i].burst < shortest)
                        selected = i, first = p[i].arrival, shortest = p[i].burst;
                }
            }
            time = first;
            if(tidx == 1) timestamp[0] = first;
            else{ timestamp[tidx++] = time; order[oidx++] = -1; }
        }
        else{
            time += p[selected].burst;
            p[selected].completion = time;
            p[selected].turnaround = p[selected].completion - p[selected].arrival;
            p[selected].waiting = p[selected].turnaround - p[selected].burst;
            p[selected].executed = 1;
            order[oidx++] = selected + 1;
            timestamp[tidx++] = time;
            done++;
        }
    }

    printf("\nExecution information (using SJF):\n");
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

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
        p[i].remaining = p[i].burst;
    }

    int time = 0, done = 0, prev = -1;
    int order[500], timestamp[500], oidx = 0, tidx = 0;
    timestamp[tidx++] = 0;

    while(done < n){
        int selected = -1, shortest_rem = INT_MAX;
        for(int i = 0; i < n; i++){
            if(p[i].arrival <= time && p[i].remaining > 0){
                if(p[i].remaining < shortest_rem) shortest_rem = p[i].remaining, selected = i;
                else if(p[i].remaining == shortest_rem){
                    if(p[i].arrival < p[selected].arrival) selected = i;
                }
            }
        }

        if(selected == -1){
            int first = INT_MAX;
            for(int i = 0; i < n; i++){
                if(p[i].arrival > time && p[i].remaining > 0){
                    if(p[i].remaining < shortest_rem && p[i].arrival < first)
                        shortest_rem = p[i].remaining, first = p[i].arrival, selected = i;
                }
            }
            time = first;
            if(tidx == 1) timestamp[0] = time;
            else{ timestamp[tidx++] = time; order[oidx++] = -1; }
        }
        else{
            if(selected != prev){
                order[oidx++] = p[selected].pid;
                if(timestamp[tidx-1] != time) timestamp[tidx++] = time;
            }

            p[selected].remaining--;
            time++;
            prev = selected;

            if(p[selected].remaining == 0){
                p[selected].completion = time;
                p[selected].turnaround = p[selected].completion - p[selected].arrival;
                p[selected].waiting = p[selected].turnaround - p[selected].burst;
                timestamp[tidx++] = time;
                done++;
            }
        }
    }

    printf("\nExecution information (using SRTF):\n");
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

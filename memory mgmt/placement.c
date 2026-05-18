#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct process{
    int id;
    int size;
    int partid;
    int hole;
};

void print(int parts[], struct process procs[], int pa, int pr){
    printf("\n%-12s%-15s%-18s%-12s%s", "Process ID", "Process Size", "Partition ID", "Hole", "Allocated?");
    for(int i = 0; i < pr; i++){
        printf("\n%-12d%-15d", procs[i].id, procs[i].size);
        if(procs[i].partid == -1) printf("%-18s%-12s", "N/A", "N/A");
        else printf("%-18d%-12d", procs[i].partid, procs[i].hole);
        printf("%d", procs[i].partid != -1);
    }
    printf("\n");
}

void first(int origparts[], struct process origprocs[], int pa, int pr){
    int parts[pa];
    struct process procs[pr];
    for(int i = 0; i < pa; i++) parts[i] = origparts[i];
    for(int i = 0; i < pr; i++) procs[i] = origprocs[i];

    for(int i = 0; i < pr; i++){
        for(int j = 0; j < pa; j++){
            if(procs[i].size < parts[j]){
                procs[i].partid = j+1;
                parts[j] -= procs[i].size;
                procs[i].hole = parts[j];
                break;
            }
        }
    }

    printf("\n========================== FIRST FIT ==========================\n");
    print(parts, procs, pa, pr);
}

void best(int origparts[], struct process origprocs[], int pa, int pr){
    int parts[pa];
    struct process procs[pr];
    for(int i = 0; i < pa; i++) parts[i] = origparts[i];
    for(int i = 0; i < pr; i++) procs[i] = origprocs[i];

    for(int i = 0; i < pr; i++){
        int selected = -1, minsize = INT_MAX;
        for(int j = 0; j < pa; j++){
            if(procs[i].size < parts[j]){
                if(parts[j] < minsize) selected = j, minsize = parts[j];
            }
        }

        if(selected != -1){
            procs[i].partid = selected+1;
            parts[selected] -= procs[i].size;
            procs[i].hole = parts[selected];
        }
    }

    printf("\n========================== BEST FIT =========================\n");
    print(parts, procs, pa, pr);
}

void next(int origparts[], struct process origprocs[], int pa, int pr){
    int parts[pa];
    struct process procs[pr];
    for(int i = 0; i < pa; i++) parts[i] = origparts[i];
    for(int i = 0; i < pr; i++) procs[i] = origprocs[i];

    int lastidx = 0;
    for(int i = 0; i < pr; i++){
        int count = 0;
        while(count < pa){
            if(procs[i].size < parts[lastidx]){
                procs[i].partid = lastidx+1;
                parts[lastidx] -= procs[i].size;
                procs[i].hole = parts[lastidx];
                break;
            }
            lastidx = (lastidx + 1) % pa;
            count++;
        }
    }

    printf("\n========================== NEXT FIT =========================\n");
    print(parts, procs, pa, pr);
}

void worst(int origparts[], struct process origprocs[], int pa, int pr){
    int parts[pa];
    struct process procs[pr];
    for(int i = 0; i < pa; i++) parts[i] = origparts[i];
    for(int i = 0; i < pr; i++) procs[i] = origprocs[i];

    for(int i = 0; i < pr; i++){
        int selected = -1, maxsize = INT_MIN;
        for(int j = 0; j < pa; j++){
            if(procs[i].size < parts[j]){
                if(parts[j] > maxsize) selected = j, maxsize = parts[j];
            }
        }

        if(selected != -1){
            procs[i].partid = selected+1;
            parts[selected] -= procs[i].size;
            procs[i].hole = parts[selected];
        }
    }

    printf("\n========================== WORST FIT =========================\n");
    print(parts, procs, pa, pr);
}

int main(){
    int pa, pr;
    printf("\nEnter number of memory partitions: ");
    scanf("%d", &pa);

    int parts[pa];
    printf("\nEnter size of each partition:\n");
    for(int i = 0; i < pa; i++) scanf("%d", &parts[i]);

    printf("\nEnter number of processes: ");
    scanf("%d", &pr);

    struct process procs[pr];
    printf("\nEnter size of each process:\n");
    for(int i = 0; i < pr; i++){
        procs[i].id = i+1;
        scanf("%d", &procs[i].size);
        procs[i].partid = -1;
    }

    printf("\nMemory partitions in system:\nID.\tSize\n");
    for(int i = 0; i < pa; i++) printf("%d\t%d\n", i+1, parts[i]);

    first(parts, procs, pa, pr);
    best(parts, procs, pa, pr);
    next(parts, procs, pa, pr);
    worst(parts, procs, pa, pr);

    return 0;
}

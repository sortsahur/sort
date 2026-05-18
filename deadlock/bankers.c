#include <stdio.h>
#include <stdlib.h>

int main(){
    int r, n;
    printf("\nEnter number of resource types: ");
    scanf("%d", &r);

    int total[r], taken[r], available[r], work[r];
    for(int i = 0; i < r; i++){
        char type = 'A' + i;
        printf("%c: ", type);
        scanf("%d", &total[i]);
        taken[i] = 0;
    }

    printf("\nEnter number of processes: ");
    scanf("%d", &n);

    int alloc[n][r], max[n][r], need[n][r], finished[n];

    printf("\nEnter details for each process:\n");
    for(int i = 0; i < n; i++){
        printf("\n===== Process %d =====\n", i+1);
        for(int j = 0; j < r; j++){
            char type = 'A' + j;
            printf("Resources Allocated [%c]: ", type);
            scanf("%d", &alloc[i][j]);
            if(taken[j] + alloc[i][j] > total[j]){
                printf("\nERROR: Instances allocated of type %c exceed the total number of instances.\n", type);
                return 1;
            }
        }
        for(int j = 0; j < r; j++) taken[j] += alloc[i][j];

        for(int j = 0; j < r; j++){
            char type = 'A' + j;
            printf("Max Requirement [%c]: ", type);
            scanf("%d", &max[i][j]);
            if(alloc[i][j] > max[i][j]){
                printf("\nERROR: Instances allocated of type %c exceed the max requirement.\n", type);
                return 1;
            }
        }

        for(int j = 0; j < r; j++) need[i][j] = max[i][j] - alloc[i][j];
        finished[i] = 0;
    }

    for(int i = 0; i < r; i++){
        available[i] = total[i] - taken[i];
        work[i] = available[i];
    }

    printf("\nProcess\t\t   Allocated\t\t      \tMax\t\t     \tNeed\t\t  Finish\n");
    printf("\t\t");
    for(int j = 0; j < r; j++) printf("%c\t", 'A'+j);
    for(int j = 0; j < r; j++) printf("%c\t", 'A'+j);
    for(int j = 0; j < r; j++) printf("%c\t", 'A'+j);
    printf("\n");
    for(int i = 0; i < n; i++){
        printf("   P%d\t        ", i);
        for(int j = 0; j < r; j++) printf("%d\t", alloc[i][j]);
        for(int j = 0; j < r; j++) printf("%d\t", max[i][j]);
        for(int j = 0; j < r; j++) printf("%d\t", need[i][j]);
        printf("   %d\n", finished[i]);
    }

    printf("\n\n\nAvailable : ");
    for(int j = 0; j < r; j++) printf("%d ", available[j]);
    printf("\n");

    int c = 0, deadlock = 0;
    int order[n];

    while(c != n){
        int prev = c;
        for(int i = 0; i < n; i++){
            int ok = 1;
            for(int j = 0; j < r; j++) if(need[i][j] > work[j]){ ok = 0; break; }
            if(finished[i]) ok = 0;

            if(ok){
                finished[i] = 1;
                printf("\nExecuting P%d:\n", i+1);
                order[c] = i;
                c++;
                for(int j = 0; j < r; j++){ work[j] += alloc[i][j]; alloc[i][j] = 0; }

                printf("\nWork : ");
                for(int j = 0; j < r; j++) printf("%d ", work[j]);
                printf("\n");
                printf("\nProcess\t\t   Allocated\t\t      \tMax\t\t     \tNeed\t\t  Finish\n");
                printf("\t\t");
                for(int j = 0; j < r; j++) printf("%c\t", 'A'+j);
                for(int j = 0; j < r; j++) printf("%c\t", 'A'+j);
                for(int j = 0; j < r; j++) printf("%c\t", 'A'+j);
                printf("\n");
                for(int k = 0; k < n; k++){
                    printf("   P%d\t        ", k);
                    for(int j = 0; j < r; j++) printf("%d\t", alloc[k][j]);
                    for(int j = 0; j < r; j++) printf("%d\t", max[k][j]);
                    for(int j = 0; j < r; j++) printf("%d\t", need[k][j]);
                    printf("   %d\n", finished[k]);
                }
                printf("\n============================================================================================================\n\n");
            }
        }

        if(prev == c){
            deadlock = 1;
            printf("\n\nSYSTEM IS IN DEADLOCK STATE. TERMINATING THE PROGRAM\n\n");
            break;
        }
    }

    printf("\n\n");
    if(!deadlock){
        printf("Safe order for execution: ");
        for(int i = 0; i < n; i++) printf("P%d\t", order[i]);
    }
    printf("\n");

    return 0;
}

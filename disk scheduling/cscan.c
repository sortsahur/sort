#include <stdio.h>
#include <stdlib.h>

void sort_arr(int arr[], int n){
    for(int i = 0; i < n-1; i++)
        for(int j = 0; j < n-i-1; j++)
            if(arr[j] > arr[j+1]){
                int t = arr[j]; arr[j] = arr[j+1]; arr[j+1] = t;
            }
}

int main(){
    int n, head, last, start = 0;
    printf("\nEnter disk size (last track index): ");
    scanf("%d", &last);
    printf("Enter initial head position: ");
    scanf("%d", &head);
    printf("Enter number of track requests: ");
    scanf("%d", &n);

    int tracks[n];
    printf("\nEnter track indices:\n");
    for(int i = 0; i < n; i++) scanf("%d", &tracks[i]);

    int lt[n], gt[n], lc = 0, gc = 0;
    printf("\nNo. of tracks: %d", last - start + 1);
    printf("\nR/W head is initially at: %d", head);
    printf("\nRequest queue: ");
    for(int i = 0; i < n; i++){
        printf("%d ", tracks[i]);
        if(tracks[i] > head) gt[gc++] = tracks[i];
        else lt[lc++] = tracks[i];
    }
    printf("\nStarting direction: Right");

    sort_arr(gt, gc);
    sort_arr(lt, lc);

    int moves = 0, totaldist = 0, curdist = 0, from = head;
    printf("\n\n\tS.no.\tFrom\tTo\tDistance\n");

    for(int i = 0; i < gc; i++){
        moves++;
        curdist = abs(gt[i] - from);
        printf("\t%d.\t%d\t%d\t%d\n", moves, from, gt[i], curdist);
        from = gt[i];
        totaldist += curdist;
    }

    moves++;
    curdist = abs(last - from);
    printf("\t%d.\t%d\t%d\t%d\n", moves, from, last, curdist);
    from = last;
    totaldist += curdist;

    moves++;
    curdist = abs(start - last);
    printf("\t%d.\t%d\t%d\t%d\n", moves, from, start, curdist);
    from = start;
    totaldist += curdist;

    for(int i = 0; i < lc; i++){
        moves++;
        curdist = abs(lt[i] - from);
        printf("\t%d.\t%d\t%d\t%d\n", moves, from, lt[i], curdist);
        from = lt[i];
        totaldist += curdist;
    }

    printf("\nOrder of execution: %d", head);
    for(int i = 0; i < gc; i++) printf(" -> %d", gt[i]);
    printf(" -> %d -> %d", last, start);
    for(int i = 0; i < lc; i++) printf(" -> %d", lt[i]);
    printf("\nTotal track distance: %d", totaldist);
    printf("\nAverage seek length: %.2f\n", (float)totaldist/moves);

    return 0;
}

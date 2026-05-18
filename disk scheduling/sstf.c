#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(){
    int n, head, disksize;
    printf("\nEnter disk size (total tracks): ");
    scanf("%d", &disksize);
    printf("Enter initial head position: ");
    scanf("%d", &head);
    printf("Enter number of track requests: ");
    scanf("%d", &n);

    int tracks[n], visited[n], order[n];
    printf("\nEnter track indices:\n");
    for(int i = 0; i < n; i++){ scanf("%d", &tracks[i]); visited[i] = 0; }

    int moves = 0, totaldist = 0, curdist = 0;
    int from = head;

    printf("\nNo. of tracks: %d", disksize);
    printf("\nR/W head is initially at: %d", head);
    printf("\nRequest queue: ");
    for(int i = 0; i < n; i++) printf("%d ", tracks[i]);

    printf("\n\n\tS.no.\tFrom\tTo\tDistance\n");

    for(int i = 0; i < n; i++){
        int closest = -1, mindist = INT_MAX;
        for(int j = 0; j < n; j++){
            if(!visited[j]){
                if(abs(tracks[j] - from) < mindist)
                    mindist = abs(tracks[j] - from), closest = j;
            }
        }

        moves++;
        curdist = mindist;
        visited[closest] = 1;
        order[i] = tracks[closest];
        printf("\t%d.\t%d\t%d\t%d\n", moves, from, tracks[closest], curdist);
        totaldist += curdist;
        from = tracks[closest];
    }

    printf("\nOrder of execution: %d", head);
    for(int i = 0; i < n; i++) printf(" -> %d", order[i]);
    printf("\nTotal track distance: %d", totaldist);
    printf("\nAverage seek length: %.2f\n", (float)totaldist/moves);

    return 0;
}

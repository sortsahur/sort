#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

int numframes;

int fifo(int ref[], int len, int nf){
    int frames[nf], pf = 0, idx = 0;
    for(int i = 0; i < nf; i++) frames[i] = -1;

    printf("\n\nFIFO:\n\tC\t");
    for(int i = 0; i < nf; i++) printf("F%d\t", i);
    printf("PF\n");

    for(int i = 0; i < len; i++){
        int absent = 1;
        for(int j = 0; j < nf; j++) if(frames[j] == ref[i]) absent = 0;

        if(absent){
            frames[idx] = ref[i];
            idx = (idx + 1) % nf;
            pf++;
        }

        printf("\t%d\t", ref[i]);
        for(int j = 0; j < nf; j++){
            if(frames[j] == -1) printf("-\t");
            else printf("%d\t", frames[j]);
        }
        printf("%d\n", absent);
    }

    printf("\nNo. of page faults using FIFO: %d\n", pf);
    printf("--------------------------------------------------------------------------\n");
    return pf;
}

int lru(int ref[], int len, int nf){
    int frames[nf], timestamps[nf], pf = 0;
    for(int i = 0; i < nf; i++){ frames[i] = -1; timestamps[i] = -1; }

    printf("\n\nLRU:\n\tC\t");
    for(int i = 0; i < nf; i++) printf("F%d\t", i);
    printf("PF\n");

    for(int i = 0; i < len; i++){
        int absent = 1;
        for(int j = 0; j < nf; j++) if(frames[j] == ref[i]){ absent = 0; timestamps[j] = i; }

        if(absent){
            pf++;
            int replace = -1;

            for(int j = 0; j < nf; j++) if(frames[j] == -1){ replace = j; break; }

            if(replace == -1){
                int mn = INT_MAX;
                for(int j = 0; j < nf; j++){
                    if(timestamps[j] < mn){ mn = timestamps[j]; replace = j; }
                }
            }

            frames[replace] = ref[i];
            timestamps[replace] = i;
        }

        printf("\t%d\t", ref[i]);
        for(int j = 0; j < nf; j++){
            if(frames[j] == -1) printf("-\t");
            else printf("%d\t", frames[j]);
        }
        printf("%d\n", absent);
    }

    printf("\nNo. of page faults using LRU: %d\n", pf);
    printf("--------------------------------------------------------------------------\n");
    return pf;
}

int opt(int ref[], int len, int nf){
    int frames[nf], pf = 0;
    for(int i = 0; i < nf; i++) frames[i] = -1;

    printf("\n\nOPTIMAL:\n\tC\t");
    for(int i = 0; i < nf; i++) printf("F%d\t", i);
    printf("PF\n");

    for(int i = 0; i < len; i++){
        int absent = 1;
        for(int j = 0; j < nf; j++) if(frames[j] == ref[i]) absent = 0;

        if(absent){
            pf++;
            int replace = -1;

            for(int j = 0; j < nf; j++) if(frames[j] == -1){ replace = j; break; }

            if(replace == -1){
                int far = -1;
                for(int j = 0; j < nf; j++){
                    int nextocc = INT_MAX;
                    for(int k = i+1; k < len; k++){
                        if(ref[k] == frames[j]){ nextocc = k; break; }
                    }
                    if(nextocc > far){ far = nextocc; replace = j; }
                }
            }

            frames[replace] = ref[i];
        }

        printf("\t%d\t", ref[i]);
        for(int j = 0; j < nf; j++){
            if(frames[j] == -1) printf("-\t");
            else printf("%d\t", frames[j]);
        }
        printf("%d\n", absent);
    }

    printf("\nNo. of page faults using OPTIMAL: %d\n", pf);
    printf("--------------------------------------------------------------------------\n");
    return pf;
}

int main(){
    int nf, len;
    printf("\nEnter number of frames: ");
    scanf("%d", &nf);
    printf("Enter length of reference string: ");
    scanf("%d", &len);

    int ref[len];
    printf("Enter the reference string (space separated page numbers):\n");
    for(int i = 0; i < len; i++) scanf("%d", &ref[i]);

    printf("\nKey:\n C = Current Process\n Fi = Frame i\n PF = Page Fault Flag\n\n");
    int fpf = fifo(ref, len, nf);
    int lpf = lru(ref, len, nf);
    int opf = opt(ref, len, nf);

    printf("\n\nSUMMARY:\n-> FIFO: %d page faults\n-> LRU: %d page faults\n-> OPTIMAL: %d page faults\n", fpf, lpf, opf);

    int mn = fpf;
    if(lpf < mn) mn = lpf;
    if(opf < mn) mn = opf;

    if(fpf == mn) printf("\nFIFO is most suitable!\n");
    else if(lpf == mn) printf("\nLRU is most suitable!\n");
    else printf("\nOPTIMAL is most suitable!\n");

    return 0;
}

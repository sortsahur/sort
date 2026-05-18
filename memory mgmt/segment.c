#include <stdio.h>
#include <stdlib.h>

struct segment{
    int base;
    int limit;
};

int main(){
    int numsegs;
    printf("\nEnter number of segments: ");
    scanf("%d", &numsegs);

    struct segment segtable[numsegs];
    printf("\nEnter segment table (base address and limit for each):\n");
    for(int i = 0; i < numsegs; i++){
        printf("Segment %d - Base: ", i);
        scanf("%d", &segtable[i].base);
        printf("Segment %d - Limit: ", i);
        scanf("%d", &segtable[i].limit);
    }

    printf("\nSegment Table:\nSeg. No.\tBase Addr.\tLimit\n");
    for(int i = 0; i < numsegs; i++)
        printf("%d\t\t%d\t\t%d\n", i, segtable[i].base, segtable[i].limit);

    int segno, offset, PA;

    printf("\n==========================================================\n\nEnter virtual address:\n");
    printf("-> Segment number: ");
    scanf("%d", &segno);

    if(segno >= numsegs || segno < 0){
        printf("\n[ERROR]: SEGMENTATION FAULT. Invalid segment number.\n");
        return 1;
    }

    printf("-> Offset: ");
    scanf("%d", &offset);

    if(offset > segtable[segno].limit){
        printf("\n[ERROR]: SEGMENTATION FAULT. Offset exceeds size of segment.\n");
        return 1;
    }

    printf("\nBase address for selected segment: %d", segtable[segno].base);
    printf("\nSize of selected segment: %d", segtable[segno].limit);

    PA = segtable[segno].base + offset;

    printf("\n==========================================================\n\nReal Address: %d\n", PA);

    return 0;
}

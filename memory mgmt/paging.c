#include <stdio.h>
#include <stdlib.h>

int main(){
    int memorysize, blocksize, numpages;
    printf("\nEnter size of memory (words): ");
    scanf("%d", &memorysize);
    printf("Enter size of each block (page/frame) (words): ");
    scanf("%d", &blocksize);

    numpages = memorysize / blocksize;
    printf("\nNumber of pages/frames: %d\n", numpages);

    int pgtable[numpages];
    printf("Enter page table values (frame number for each page):\n");
    for(int i = 0; i < numpages; i++){
        printf("Page %d -> Frame: ", i);
        scanf("%d", &pgtable[i]);
    }

    int VA, PA;
    printf("\nSize of memory = %d words", memorysize);
    printf("\nSize of each block (page/frame) = %d words", blocksize);
    printf("\n\nPage Table Contents:\nLocation\tValue\n");
    for(int i = 0; i < numpages; i++) printf("%d\t\t%d\n", i, pgtable[i]);

    printf("\n==========================================================\n\nEnter virtual address: ");
    scanf("%d", &VA);

    int pageno = VA / blocksize;

    if(pageno >= numpages){
        printf("\n[ERROR] Invalid virtual address!\n");
        return 0;
    }

    int offset = VA % blocksize;
    int frameno = pgtable[pageno];
    PA = frameno * blocksize + offset;

    printf("\nPage Size: %d", blocksize);
    printf("\nPage Number: %d", pageno);
    printf("\nOffset: %d", offset);
    printf("\nFrame Number: %d", frameno);
    printf("\n\n==========================================================\n\nReal Address: %d\n", PA);

    return 0;
}

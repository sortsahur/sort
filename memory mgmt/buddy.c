#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

#define MAX_BLOCKS 200

struct block{
    char id;
    int size;
    int free;
};

struct block mem[MAX_BLOCKS];
int memcount = 0;
char id = 'A';

void print(){
    printf("\nMemory state:\n");
    for(int i = 0; i < memcount; i++)
        printf("[ %dK (%c) ]\t", mem[i].size, mem[i].id);
    printf("\n");
}

void request(){
    int req;
    printf("\nEnter size of requested space for process %c: ", id);
    scanf("%d", &req);

    int target = (int)pow(2, ceil(log2(req)));

    for(int i = 0; i < memcount; i++){
        if(mem[i].free && mem[i].size >= target){
            while(mem[i].size > target){
                mem[i].size /= 2;
                for(int j = memcount; j > i+1; j--) mem[j] = mem[j-1];
                mem[i+1].id = ' ';
                mem[i+1].size = mem[i].size;
                mem[i+1].free = 1;
                memcount++;
            }

            mem[i].free = 0;
            mem[i].id = id;

            printf("Memory block of size %dK allocated to %c(%dK)\n", mem[i].size, id, req);
            print();
            id++;
            return;
        }
    }

    printf("[ERROR] Insufficient memory. Unable to allocate space.\n");
}

void release(){
    char relid;
    printf("\nEnter ID of process to release space: ");
    scanf(" %c", &relid);
    relid = toupper(relid);

    int found = 0;
    for(int i = 0; i < memcount; i++){
        if(mem[i].id == relid){
            mem[i].id = ' ';
            mem[i].free = 1;
            found = 1;
        }
    }

    if(!found){
        printf("[ERROR] Process not found in the memory.\n");
        return;
    }

    int merged = 1;
    while(merged){
        merged = 0;
        for(int i = 0; i < memcount-1; i++){
            if(mem[i].size == mem[i+1].size && mem[i].free && mem[i+1].free){
                mem[i].size *= 2;
                for(int j = i+1; j < memcount-1; j++) mem[j] = mem[j+1];
                memcount--;
                merged = 1;
                break;
            }
        }
    }

    printf("Space for process %c released.\n", relid);
    print();
}

int main(){
    int totalsize, c;
    printf("\nEnter total memory size (in KB): ");
    scanf("%d", &totalsize);

    mem[0].id = ' ';
    mem[0].size = totalsize;
    mem[0].free = 1;
    memcount = 1;

    printf("\n========== BUDDY SYSTEM ==========\n\nInitial memory block size = %dkb\n", totalsize);

    do{
        printf("\nChoose an operation:\n 1. Request space\n 2. Release space\n 3. Exit\nYour choice: ");
        scanf("%d", &c);

        switch(c){
            case 1: request(); break;
            case 2: release(); break;
            case 3: printf("\nExiting. Thank you!"); break;
            default: printf("\nInvalid choice.");
        }
    } while(c != 3);

    return 0;
}

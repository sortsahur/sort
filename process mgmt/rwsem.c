#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdlib.h>

int NR, NW;
sem_t rcMutex, dataMutex;
int rc = 0, data = 0;

void down(sem_t *s){ sem_wait(s); }
void up(sem_t *s){ sem_post(s); }

void* reader(void* args){
    int id = *(int*) args;
    while(1){
        down(&rcMutex);
        rc++;
        if(rc == 1) down(&dataMutex);
        up(&rcMutex);

        printf("Reader %d reads: %d\n", id, data);
        sleep(1);

        down(&rcMutex);
        rc--;
        if(rc == 0) up(&dataMutex);
        up(&rcMutex);
        sleep(1);
    }
    return NULL;
}

void* writer(void* args){
    int id = *(int*) args;
    while(1){
        down(&dataMutex);
        data++;
        printf("Writer %d writes: %d\n", id, data);
        sleep(1);
        up(&dataMutex);
        sleep(1);
    }
    return NULL;
}

int main(){
    printf("Enter number of readers: ");
    scanf("%d", &NR);
    printf("Enter number of writers: ");
    scanf("%d", &NW);

    sem_init(&rcMutex, 0, 1);
    sem_init(&dataMutex, 0, 1);

    int *rd = (int*)malloc(NR * sizeof(int));
    int *wr = (int*)malloc(NW * sizeof(int));
    pthread_t *r = (pthread_t*)malloc(NR * sizeof(pthread_t));
    pthread_t *w = (pthread_t*)malloc(NW * sizeof(pthread_t));

    for(int i = 0; i < NR; i++){
        rd[i] = i + 1;
        pthread_create(&r[i], NULL, reader, &rd[i]);
    }

    for(int i = 0; i < NW; i++){
        wr[i] = i + 1;
        pthread_create(&w[i], NULL, writer, &wr[i]);
    }

    for(int i = 0; i < NR; i++) pthread_join(r[i], NULL);
    for(int i = 0; i < NW; i++) pthread_join(w[i], NULL);

    free(rd);
    free(wr);
    free(r);
    free(w);

    return 0;
}

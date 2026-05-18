#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

int NR, NW;
pthread_mutex_t rcMutex, dataMutex;
int rc = 0, data = 0;

void* reader(void* args){
    int id = *(int*) args;
    while(1){
        pthread_mutex_lock(&rcMutex);
        rc++;
        if(rc == 1) pthread_mutex_lock(&dataMutex);
        pthread_mutex_unlock(&rcMutex);
        usleep(800000);

        printf("Reader %d reads %d\n", id, data);
        sleep(1);

        pthread_mutex_lock(&rcMutex);
        rc--;
        if(rc == 0) pthread_mutex_unlock(&dataMutex);
        pthread_mutex_unlock(&rcMutex);
        usleep(800000);
    }
    return NULL;
}

void* writer(void* args){
    int id = *(int*) args;
    while(1){
        pthread_mutex_lock(&dataMutex);
        data++;
        printf("Writer %d writes %d\n", id, data);
        pthread_mutex_unlock(&dataMutex);
        sleep(1);
    }
    return NULL;
}

int main(){
    printf("Enter number of readers: ");
    scanf("%d", &NR);
    printf("Enter number of writers: ");
    scanf("%d", &NW);

    pthread_mutex_init(&rcMutex, NULL);
    pthread_mutex_init(&dataMutex, NULL);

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

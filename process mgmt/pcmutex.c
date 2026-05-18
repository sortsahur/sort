#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

int N, NP, NC;
pthread_mutex_t mutex;
int *buffer;
int ip = 0, op = 0, count = 0;

void* producer(void* args){
    int id = *(int*) args;
    while(1){
        int val = rand() % 50 + id;
        pthread_mutex_lock(&mutex);
        if(count == N){
            pthread_mutex_unlock(&mutex);
            continue;
        }
        buffer[ip] = val;
        printf("Producer %d produces %d at location %d\n", id, val, ip);
        ip = (ip + 1) % N;
        count++;
        pthread_mutex_unlock(&mutex);
        usleep(300000);
    }
    return NULL;
}

void* consumer(void* args){
    int id = *(int*) args;
    while(1){
        pthread_mutex_lock(&mutex);
        if(count == 0){
            pthread_mutex_unlock(&mutex);
            continue;
        }
        printf("Consumer %d consumes %d from location %d\n", id, buffer[op], op);
        op = (op + 1) % N;
        count--;
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    return NULL;
}

int main(){
    printf("Enter buffer size: ");
    scanf("%d", &N);
    printf("Enter number of producers: ");
    scanf("%d", &NP);
    printf("Enter number of consumers: ");
    scanf("%d", &NC);

    buffer = (int*)malloc(N * sizeof(int));
    pthread_mutex_init(&mutex, NULL);

    int *prod = (int*)malloc(NP * sizeof(int));
    int *cons = (int*)malloc(NC * sizeof(int));
    pthread_t *p = (pthread_t*)malloc(NP * sizeof(pthread_t));
    pthread_t *c = (pthread_t*)malloc(NC * sizeof(pthread_t));

    for(int i = 0; i < NP; i++){
        prod[i] = i + 1;
        pthread_create(&p[i], NULL, producer, &prod[i]);
    }

    for(int i = 0; i < NC; i++){
        cons[i] = i + 1;
        pthread_create(&c[i], NULL, consumer, &cons[i]);
    }

    for(int i = 0; i < NP; i++) pthread_join(p[i], NULL);
    for(int i = 0; i < NC; i++) pthread_join(c[i], NULL);

    free(buffer);
    free(prod);
    free(cons);
    free(p);
    free(c);

    return 0;
}

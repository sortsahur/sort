#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdlib.h>

int N, NP, NC;
sem_t mutex_sem, nempty, nfull;
int *buffer;
int ip = 0, op = 0;

void down(sem_t* s){ sem_wait(s); }
void up(sem_t* s){ sem_post(s); }

void* producer(void* args){
    int id = *(int*) args;
    while(1){
        int item = rand() % 50 + id;
        down(&nempty);
        down(&mutex_sem);
        buffer[ip] = item;
        printf("Producer %d produces item %d at location %d\n", id, item, ip);
        ip = (ip + 1) % N;
        up(&mutex_sem);
        up(&nfull);
        sleep(1);
    }
    return NULL;
}

void* consumer(void* args){
    int id = *(int*) args;
    while(1){
        down(&nfull);
        down(&mutex_sem);
        printf("Consumer %d consumes item %d from location %d\n", id, buffer[op], op);
        buffer[op] = -1;
        op = (op + 1) % N;
        up(&mutex_sem);
        up(&nempty);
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

    sem_init(&mutex_sem, 0, 1);
    sem_init(&nempty, 0, N);
    sem_init(&nfull, 0, 0);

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

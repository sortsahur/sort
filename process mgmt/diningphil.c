#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <stdlib.h>

#define THINKING 0
#define HUNGRY 1
#define EATING 2

int N;
sem_t mutex_sem;
sem_t *s;
int *state;

void down(sem_t* s){ sem_wait(s); }
void up(sem_t* s){ sem_post(s); }

void think(int id){
    printf("Philosopher %d is THINKING\n", id+1);
    sleep(1);
}

void eat(int id){
    printf("Philosopher %d is EATING\n", id+1);
    sleep(1);
}

void test(int id){
    if(state[id] == HUNGRY && state[((id-1)+N)%N] != EATING && state[(id+1)%N] != EATING){
        state[id] = EATING;
        up(&s[id]);
    }
}

void take_forks(int id){
    down(&mutex_sem);
    state[id] = HUNGRY;
    printf("Philosopher %d is HUNGRY\n", id+1);
    test(id);
    up(&mutex_sem);
    sleep(1);
    down(&s[id]);
}

void put_forks(int id){
    down(&mutex_sem);
    state[id] = THINKING;
    printf("Philosopher %d is THINKING\n", id+1);
    test(((id-1)+N)%N);
    test((id+1)%N);
    up(&mutex_sem);
    sleep(1);
}

void* philosopher(void* args){
    int id = *(int*) args;
    while(1){
        think(id);
        take_forks(id);
        eat(id);
        put_forks(id);
    }
    return NULL;
}

int main(){
    printf("Enter number of philosophers: ");
    scanf("%d", &N);

    s = (sem_t*)malloc(N * sizeof(sem_t));
    state = (int*)malloc(N * sizeof(int));

    sem_init(&mutex_sem, 0, 1);
    for(int i = 0; i < N; i++) sem_init(&s[i], 0, 0);

    int *phils = (int*)malloc(N * sizeof(int));
    pthread_t *p = (pthread_t*)malloc(N * sizeof(pthread_t));

    for(int i = 0; i < N; i++){
        phils[i] = i;
        pthread_create(&p[i], NULL, philosopher, &phils[i]);
    }

    for(int i = 0; i < N; i++) pthread_join(p[i], NULL);

    free(s);
    free(state);
    free(phils);
    free(p);

    return 0;
}

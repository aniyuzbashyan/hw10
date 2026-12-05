#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define K 3
#define N 6

sem_t printers;
pthread_mutex_t mutex;
int active = 0;

void *print_job(void *arg) {
    int id = *(int *)arg;

    sem_wait(&printers);

    pthread_mutex_lock(&mutex);
    active++;
    printf("Thread %d is printing... Active: %d\n", id, active);
    pthread_mutex_unlock(&mutex);

    usleep(200000);

    pthread_mutex_lock(&mutex);
    active--;
    printf("Thread %d finished. Active: %d\n", id, active);
    pthread_mutex_unlock(&mutex);

    sem_post(&printers);

    return NULL;
}

int main() {
    pthread_t threads[N];
    int ids[N] = {1, 2, 3, 4, 5, 6};

    sem_init(&printers, 0, K);
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < N; i++)
        pthread_create(&threads[i], NULL, print_job, &ids[i]);

    for (int i = 0; i < N; i++)
        pthread_join(threads[i], NULL);

    sem_destroy(&printers);
    pthread_mutex_destroy(&mutex);

    printf("All print jobs finished\n");

    return 0;
}

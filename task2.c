#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define N 4
#define M 1000

long long balance = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spin;

int use_spin = 0;
int use_long = 0;

void *bank(void *arg) {
    int change = *(int *)arg;

    for (int i = 0; i < M; i++) {
        if (use_spin)
            pthread_spin_lock(&spin);
        else
            pthread_mutex_lock(&mutex);

        balance += change;

        if (use_long)
            usleep(100);

        if (use_spin)
            pthread_spin_unlock(&spin);
        else
            pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t threads[N];
    int changes[N] = {1, 1, -1, -1};

    if (argc != 3) {
        printf("Usage: ./task2 mutex|spin short|long\n");
        return 1;
    }

    if (strcmp(argv[1], "spin") == 0)
        use_spin = 1;
    else if (strcmp(argv[1], "mutex") != 0)
        return 1;

    if (strcmp(argv[2], "long") == 0)
        use_long = 1;
    else if (strcmp(argv[2], "short") != 0)
        return 1;

    pthread_mutex_init(&mutex, NULL);
    pthread_spin_init(&spin, 0);

    for (int i = 0; i < N; i++)
        pthread_create(&threads[i], NULL, bank, &changes[i]);

    for (int i = 0; i < N; i++)
        pthread_join(threads[i], NULL);

    printf("Final balance: %lld\n", balance);

    pthread_mutex_destroy(&mutex);
    pthread_spin_destroy(&spin);

    return 0;
}

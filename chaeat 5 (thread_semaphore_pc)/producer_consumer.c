#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define BUFFER_SIZE 5

void *consumer(void *arg);
void *producer(void *arg);

sem_t empty, full;
pthread_mutex_t mutex;
int buffer[BUFFER_SIZE];
int counter = 0;

int main()
{
    int np, nc, i;

    pthread_mutex_init(&mutex, NULL);
    sem_init(&full, 0, 0);
    sem_init(&empty, 0, BUFFER_SIZE);

    srand(time(NULL));  // Seed random numbers

    printf("Enter number of producers: ");
    scanf("%d", &np);
    printf("Enter number of consumers: ");
    scanf("%d", &nc);

    pthread_t p[np], c[nc];

    // Create producer threads
    for(i = 0; i < np; i++)
        pthread_create(&p[i], NULL, producer, NULL);

    // Create consumer threads
    for(i = 0; i < nc; i++)
        pthread_create(&c[i], NULL, consumer, NULL);

    // Wait for all producers
    for(i = 0; i < np; i++)
        pthread_join(p[i], NULL);

    // Wait for all consumers
    for(i = 0; i < nc; i++)
        pthread_join(c[i], NULL);

    return 0;
}

void *producer(void *arg)
{
    int item = rand() % 100;

    sem_wait(&empty);             // Wait if buffer is full
    pthread_mutex_lock(&mutex);   // Lock buffer

    buffer[counter++] = item;
    printf("Producer produced %d\n", item);

    pthread_mutex_unlock(&mutex);
    sem_post(&full);              // Increment full slots

    sleep(1);
    pthread_exit(0);
}

void *consumer(void *arg)
{
    int item;

    sem_wait(&full);              // Wait if buffer is empty
    pthread_mutex_lock(&mutex);   // Lock buffer

    item = buffer[--counter];
    printf("Consumer consumed %d\n", item);

    pthread_mutex_unlock(&mutex);
    sem_post(&empty);             // Increment empty slots

    sleep(1);
    pthread_exit(0);
}


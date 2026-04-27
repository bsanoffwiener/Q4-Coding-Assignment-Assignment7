#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
 
#define NUM_PHILOSOPHERS 2
#define EAT_COUNT 5
 
pthread_mutex_t forks[NUM_PHILOSOPHERS];
 
void think(int philosopher_id) {
    printf("Philosopher %d is thinking.\n", philosopher_id);
    sleep(1);
}
 
void eat(int philosopher_id) {
    printf("Philosopher %d is eating.\n", philosopher_id);
    sleep(1);
}
 
void* philosopher(void* arg) {
    int id = *(int*)arg;
 
    /*
        There are two philosophers and two forks.
        Philosopher 0 and Philosopher 1 both need fork 0 and fork 1.
 
        To prevent deadlock, both philosophers acquire the forks in the
        same global order: fork 0 first, then fork 1.
 
        This breaks circular wait, which is one of the required conditions
        for deadlock.
    */
 
    int first_fork = 0;
    int second_fork = 1;
 
    for (int i = 0; i < EAT_COUNT; i++) {
        think(id);
 
        printf("Philosopher %d is hungry.\n", id);
 
        pthread_mutex_lock(&forks[first_fork]);
        printf("Philosopher %d picked up fork %d.\n", id, first_fork);
 
        pthread_mutex_lock(&forks[second_fork]);
        printf("Philosopher %d picked up fork %d.\n", id, second_fork);
 
        eat(id);
 
        pthread_mutex_unlock(&forks[second_fork]);
        printf("Philosopher %d put down fork %d.\n", id, second_fork);
 
        pthread_mutex_unlock(&forks[first_fork]);
        printf("Philosopher %d put down fork %d.\n", id, first_fork);
    }
 
    return NULL;
}
 
int main() {
    pthread_t philosophers[NUM_PHILOSOPHERS];
    int ids[NUM_PHILOSOPHERS];
 
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        if (pthread_mutex_init(&forks[i], NULL) != 0) {
            perror("Failed to initialize mutex");
            return 1;
        }
    }
 
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        ids[i] = i;
 
        if (pthread_create(&philosophers[i], NULL, philosopher, &ids[i]) != 0) {
            perror("Failed to create philosopher thread");
            return 1;
        }
    }
 
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_join(philosophers[i], NULL);
    }
 
    for (int i = 0; i < NUM_PHILOSOPHERS; i++) {
        pthread_mutex_destroy(&forks[i]);
    }
 
    printf("Simulation finished.\n");
 
    return 0;
}

/**
 * CMPE 312 - Operating Systems Project
 * The Santa Claus Problem - Implementation in C
 * Student: Asrin Kartal Kayali
 *
 * Santa sleeps until awakened by either:
 *   (1) All 9 reindeer returning from vacation, OR
 *   (2) A group of 3 elves needing help.
 * Reindeer have higher priority than elves.
 *
 * Synchronization:
 *   - mutex        : protects shared counters
 *   - santaSem     : wakes Santa (init 0)
 *   - reindeerSem  : reindeer wait for sleigh (init 0)
 *   - elfSem       : elves wait for help (init 0)
 *   - elfDoorMutex : turnstile limiting elf group to 3 (init 3)
 */

#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_REINDEER 9
#define NUM_ELVES 10
#define ELF_GROUP_SIZE 3
#define MAX_ROUNDS 5 /* Simulation stops after this many Santa events */

/* Shared counters */
int reindeer_count = 0;
int elf_count = 0;
int rounds_completed = 0;
volatile int simulation_done = 0; /* Flag to signal all threads to stop */

/* Synchronization primitives */
sem_t santaSem;
sem_t reindeerSem;
sem_t elfSem;
sem_t elfDoorMutex; /* Only 3 elves can queue at Santa's door at a time */
pthread_mutex_t mutex;

/* Santa wakes up, checks reindeer first (priority), then elves */
void *santa_claus(void *arg) {
  (void)arg;

  while (!simulation_done) {
    printf(">> Santa: Sleeping...\n");
    sem_wait(&santaSem);

    pthread_mutex_lock(&mutex);

    if (reindeer_count == NUM_REINDEER) {
      /* All 9 reindeer arrived - prepare sleigh and deliver toys */
      printf(">> Santa: All reindeer are back! Preparing the sleigh...\n");
      for (int i = 0; i < NUM_REINDEER; i++)
        sem_post(&reindeerSem);
      reindeer_count = 0;
      rounds_completed++;
      printf(">> Santa: Gifts delivered! (Round %d/%d)\n\n", rounds_completed,
             MAX_ROUNDS);
    } else if (elf_count == ELF_GROUP_SIZE) {
      /* 3 elves formed a group - help them with toy design */
      printf(">> Santa: Helping 3 elves...\n");
      for (int i = 0; i < ELF_GROUP_SIZE; i++)
        sem_post(&elfSem);
      elf_count = 0;
      rounds_completed++;
      printf(">> Santa: Done helping elves. (Round %d/%d)\n\n",
             rounds_completed, MAX_ROUNDS);
    }

    /* Stop simulation after MAX_ROUNDS events */
    if (rounds_completed >= MAX_ROUNDS) {
      simulation_done = 1;
      /* Unblock any waiting threads so they can exit */
      for (int i = 0; i < NUM_REINDEER; i++)
        sem_post(&reindeerSem);
      for (int i = 0; i < ELF_GROUP_SIZE; i++)
        sem_post(&elfSem);
      for (int i = 0; i < NUM_ELVES; i++)
        sem_post(&elfDoorMutex);
    }

    pthread_mutex_unlock(&mutex);
  }

  printf("\n>> Santa: Simulation complete after %d rounds.\n", MAX_ROUNDS);
  return NULL;
}

/* Reindeer goes on vacation, returns, last one wakes Santa */
void *reindeer(void *arg) {
  int id = *(int *)arg;

  while (!simulation_done) {
    sleep(rand() % 5 + 3); /* Vacation */

    if (simulation_done)
      break;

    pthread_mutex_lock(&mutex);
    reindeer_count++;
    printf("  [Reindeer %d] Returned. (Total: %d/%d)\n", id, reindeer_count,
           NUM_REINDEER);

    /* Last reindeer wakes Santa */
    if (reindeer_count == NUM_REINDEER)
      sem_post(&santaSem);
    pthread_mutex_unlock(&mutex);

    /* Wait for Santa to prepare the sleigh */
    sem_wait(&reindeerSem);
    if (simulation_done)
      break;
    printf("  [Reindeer %d] Hitched to the sleigh!\n", id);
  }
  return NULL;
}

/*
 * Elf works, then needs help. elfDoorMutex (init=3) acts as a gate:
 * only 3 elves can queue at Santa's door. The 4th elf blocks until
 * the current group is helped and releases their slots.
 */
void *elf(void *arg) {
  int id = *(int *)arg;

  while (!simulation_done) {
    sleep(rand() % 3 + 1); /* Work on toys */

    if (simulation_done)
      break;

    /* Gate: acquire 1 of 3 door slots */
    sem_wait(&elfDoorMutex);
    if (simulation_done)
      break;

    pthread_mutex_lock(&mutex);
    elf_count++;
    printf("  [Elf %d] Needs help. (At door: %d/%d)\n", id, elf_count,
           ELF_GROUP_SIZE);

    /* 3rd elf wakes Santa */
    if (elf_count == ELF_GROUP_SIZE)
      sem_post(&santaSem);
    pthread_mutex_unlock(&mutex);

    /* Wait for Santa's help */
    sem_wait(&elfSem);
    if (simulation_done)
      break;
    printf("  [Elf %d] Got help, back to work.\n", id);

    /* Release door slot for next elf */
    sem_post(&elfDoorMutex);
  }
  return NULL;
}

int main() {
  srand(time(NULL));

  pthread_t santaThread;
  pthread_t reindeerThreads[NUM_REINDEER];
  pthread_t elfThreads[NUM_ELVES];

  /* Separate ID arrays to prevent race condition on thread args */
  int reindeerIds[NUM_REINDEER];
  int elfIds[NUM_ELVES];

  /* Initialize semaphores and mutex */
  sem_init(&santaSem, 0, 0);
  sem_init(&reindeerSem, 0, 0);
  sem_init(&elfSem, 0, 0);
  sem_init(&elfDoorMutex, 0, ELF_GROUP_SIZE); /* 3 slots */
  pthread_mutex_init(&mutex, NULL);

  printf("============================================\n");
  printf("  Santa Claus Problem - Simulation\n");
  printf("  Reindeer: %d | Elves: %d | Rounds: %d\n", NUM_REINDEER, NUM_ELVES,
         MAX_ROUNDS);
  printf("============================================\n\n");

  pthread_create(&santaThread, NULL, santa_claus, NULL);

  for (int i = 0; i < NUM_REINDEER; i++) {
    reindeerIds[i] = i + 1;
    pthread_create(&reindeerThreads[i], NULL, reindeer, &reindeerIds[i]);
  }

  for (int i = 0; i < NUM_ELVES; i++) {
    elfIds[i] = i + 1;
    pthread_create(&elfThreads[i], NULL, elf, &elfIds[i]);
  }

  /* Wait for Santa to finish all rounds */
  pthread_join(santaThread, NULL);

  /* Signal remaining threads and wait for them */
  simulation_done = 1;
  for (int i = 0; i < NUM_REINDEER; i++)
    pthread_join(reindeerThreads[i], NULL);
  for (int i = 0; i < NUM_ELVES; i++)
    pthread_join(elfThreads[i], NULL);

  /* Cleanup */
  sem_destroy(&santaSem);
  sem_destroy(&reindeerSem);
  sem_destroy(&elfSem);
  sem_destroy(&elfDoorMutex);
  pthread_mutex_destroy(&mutex);

  return 0;
}

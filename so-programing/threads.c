#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef int32_t i32;

#define N 3

typedef struct Thread {
  int id;
  int value;
}Thread;

void *double_n(void *arg)
{
  Thread* thread = arg;
  thread->value = thread->id * 10;

  return NULL;
}

void free_thread(Thread **params_t)
{
  for (i32 i = 0; i < N; i++) {
    free(params_t[i]);
  }
}

i32 main(void)
{
  pthread_t thread[N];
  Thread *params_t[N];

  for (i32 i = 0; i < N; i++) {
    params_t[i] = malloc(sizeof *params_t[i]);
    if (params_t[i] == NULL) { perror("malloc"); return -1; }

    params_t[i]->id = i + 1;

    i32 err = pthread_create(&thread[i], NULL, double_n, params_t[i]);
    if (err != 0) {
      fprintf(stderr, "Error in thread creation: %d\n", err);
      return -1;
    }
  }

  for (i32 i = 0; i < N; i++) {
    i32 err = pthread_join(thread[i], NULL);
    if (err != 0) {
      fprintf(stderr, "Error on wait thread: %d\n", err);
      return -1;
    }
  }

  for(i32 i = 0; i < N; i++) {
    printf("Thread %d values: ID: %d | VALUE: %d\n", i + 1, params_t[i]->id, params_t[i]->value);
  }

  free_thread(params_t);

  return 0;
}

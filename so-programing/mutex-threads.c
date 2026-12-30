#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

typedef int32_t i32;

#define NUM_T 2

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
static int ready = 0;
static int global_data = 0;
static _Thread_local int thread_data = 0;

void *define_datas(void *arg)
{
  i32 idx = (i32)(intptr_t)arg;
  sleep(1);

  pthread_mutex_lock(&mutex);

  thread_data += 100;
  if (idx == 0) {
    global_data += 10;
  } else {
    global_data += 20;
  }

  ready++;
  pthread_cond_signal(&cond);
  pthread_mutex_unlock(&mutex);

  return (void*)(intptr_t)thread_data;
}

int main(void)
{
  pthread_t t[NUM_T];
  void *t_returns[NUM_T];

  for (i32 i = 0; i < NUM_T; i++) {
    i32 err = pthread_create(&t[i], NULL, define_datas, (void*)(intptr_t)i);
    if (err != 0) {
      fprintf(stderr, "Error in thread creation, code: %d\n", err);
      return -1;
    }
  }

  pthread_mutex_lock(&mutex);
  while(ready < NUM_T) {
    printf("waiting...\n");
    pthread_cond_wait(&cond, &mutex);
  }
  printf("Receive data: Global: %d\n", global_data);
  pthread_mutex_unlock(&mutex);

  for(i32 i = 0; i < NUM_T; i++) {
    pthread_join(t[i], &t_returns[i]);

    printf("Receive thread %lu returns: Thread return: %d\n", t[i], (int)(intptr_t)t_returns[i]);
  }

  return 0;
}

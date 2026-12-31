#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>

// static volatile sig_atomic_t receive = 0;
static atomic_int receive = 0;

void handle(int sig)
{
  receive = sig;
}

void *send_signal(void *arg)
{
  (void)arg;
  raise(SIGTERM);

  printf("\nSIGTERM ignored\n\n");

  raise(SIGUSR1);

  return NULL;
}

int main(void)
{
  signal(SIGTERM, SIG_IGN);

  struct sigaction sa = {0};
  sa.sa_handler = handle;
  if(sigaction(SIGUSR1, &sa, NULL) < 0) { perror("sigaction"); return -1; }

  pthread_t t;
  int err = pthread_create(&t, NULL, send_signal, NULL);
  if (err != 0) { fprintf(stderr, "Error in thread create: %d\n", err); return -1;  }

  while (!receive) {
    printf("Running program...\n");
    usleep(1000);
  }

  pthread_join(t, NULL);

  printf("\nProgram stopped by signal: %d\n\n", receive);
  fflush(stdout);

  if (signal(SIGKILL, SIG_IGN) == SIG_ERR) { perror("SIGKILL"); } // tenta ignorar o sigkill

  pid_t pid = getpid();
  kill(pid, SIGKILL);

  return 0;
}

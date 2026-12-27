#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdint.h>

typedef int32_t i32;

i32 global = 100;

int main(void)
{
  i32 local = 50;

  printf("[Dad] - Create a fork...\n");
  fflush(stdout);

  pid_t pid = fork();
  if (pid < 0) { perror("fork"); return 1; }

  if (pid == 0) {
    global += 100;
    local += 100;

    printf("[Child] - Change variables...\n");
    printf("[Child] - Global: %d | Local: %d\n", global, local);

    exit(0);
  }

  int stats;
  if(waitpid(pid, &stats, 0) < 0) { perror("waitpid"); return 1; }

  if (WIFEXITED(stats)) {
    printf("[Dad] - children normal finalized stats = %d\n", WEXITSTATUS(stats));
  }

  if (WIFSIGNALED(stats)) {
    printf("[Dad] - children killed by signal %d\n", WTERMSIG(stats));
  }

  printf("[Dad] - Global: %d | Local: %d\n", global, local);

  printf("[Dad] - Finalize process\n");
}

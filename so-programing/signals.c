#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
  pid_t pid = fork();
  if (pid < 0) { perror("fork"); return -1; }

  if (pid == 0) {
    pause();

    _exit(0);
  }

  sleep(1);
  kill(pid, SIGTERM);

  int st;
  waitpid(pid, &st, 0);

  if (WIFSIGNALED(st)) {
    fprintf(stderr, "[Dad] - Child process killed from signal: %d\n", WTERMSIG(st));
    return -1;
  }

  if (WIFEXITED(st)) {
    printf("[Dad] - Child process exited from status: %d\n", WEXITSTATUS(st));
  }

  return 0;
}

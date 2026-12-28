#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
  if (argc < 2) {
    fprintf(stderr, "uso: %s [command] [args]\n", argv[0]);
    return 1;
  }

  char **args = &argv[1];

  dprintf(STDOUT_FILENO, "[Dad] - Creating a fork for run %s command\n", argv[1]);

  pid_t pid = fork();
  if (pid < 0) { perror("fork"); return 1; }

  if (pid == 0) {
    dprintf(STDOUT_FILENO, "[Child] - changing app to %s\n", argv[1]);
    dprintf(STDOUT_FILENO, "[Child] - run command and flags\n\n");

    execvp(argv[1], args);

    int err = errno;
    perror(argv[1]);
    _exit(err == ENOENT ? 127 : 126);
  }

  int c_stats;
  if(wait(&c_stats) < 0) { perror("wait"); return 1; }

  if (WIFSIGNALED(c_stats)) {
    dprintf(STDERR_FILENO, "\n[Dad] - child killed with %d status\n", WTERMSIG(c_stats));

    return 128 + WTERMSIG(c_stats);
  }

  if (WIFEXITED(c_stats)) {
    int code = WEXITSTATUS(c_stats);
    dprintf(STDOUT_FILENO, "\n[Dad] - child exited with %d status\n", code);

    return code;
  }

  return 0;
}

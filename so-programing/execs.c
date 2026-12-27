#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

typedef int32_t i32;

typedef enum Command {
  EXECL = 1,
  EXECLE,
  EXECLP,
  EXECV,
  EXECVE,
  EXECVP,
  COMMAND_UNKNOWN
}Command;

Command get_command(char *s);
void make_exec(char *command);

i32 main(int argc, char *argv[])
{
  if (argc < 2) {
    fprintf(stderr, "uso: %s (execl, execv...)\n", argv[0]);
    return 1;
  }

  char *command = argv[1];
  make_exec(command);
  return 1;
}

Command get_command(char *s)
{
  if (strcmp(s, "execl") == 0) { return EXECL; }
  if (strcmp(s, "execle") == 0) { return EXECLE; }
  if (strcmp(s, "execlp") == 0) { return EXECLP; }
  if (strcmp(s, "execv") == 0) { return EXECV; }
  if (strcmp(s, "execve") == 0) { return EXECVE; }
  if (strcmp(s, "execvp") == 0) { return EXECVP; }

  return COMMAND_UNKNOWN;
}

void make_exec(char *command)
{
  char *ls_path = "/usr/bin/ls";
  char *env_path = "/usr/bin/env";
  char *args_v_ls[] = {"ls", "-1", NULL};
  char *args_v_env[] = {"env", NULL};
  char *env_e[] = {"ENV1=teste", "ENV2=teste", "ENV3=teste", NULL};

  switch(get_command(command)) {
    case EXECL:
      execl(ls_path, "ls", "-1", (char*)NULL);
      perror("execl");

    break;
    case EXECLE:
      execle(env_path, "env", (char*)NULL, env_e);
      perror("execle");

    break;
    case EXECLP:
      execlp("ls", "ls", "-1", (char*)NULL);
      perror("execlp");

    break;
    case EXECV:
      execv(ls_path, args_v_ls);
      perror("execv");

    break;
    case EXECVE:
      execve(env_path, args_v_env, env_e);
      perror("execve");

    break;
    case EXECVP:
      execvp("ls", args_v_ls);
      perror("execvp");

    break;
    default:
      fprintf(stderr, "Undefined command, use execl, execle, execlp, execv, execve or execvp\n");
    break;
  }
}

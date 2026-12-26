#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

void move_fd(int fd, int offset)
{
  off_t ls = lseek(fd, offset, SEEK_SET);
  if (ls == -1) { perror("lseek"); return; }
}

void create_and_write_file(const char *s)
{
  int fd = open("test.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
  if (fd == -1) { perror("open"); return; }

  ssize_t w = write(fd, s, strlen(s));
  if (w == -1) { perror("write"); return; }
  if ((size_t)w != strlen(s)) {
    fprintf(stderr, "partial writing %zd bytes\n", w);
  }

  if (close(fd) != 0) { perror("close"); return; };
}

void write_in_screen(const char *s)
{
  ssize_t w = write(STDOUT_FILENO, s, strlen(s)); // 0- stdin, 1- stdout, 2- stderr

  if (w == -1 || w != strlen(s)) {
    perror("write"); return;
  }
  if ((size_t)w != strlen(s)) {
    fprintf(stderr, "partial writing %zd bytes\n", w);
    return;
  }
}

void read_file(const char *path)
{
  int fd = open(path, O_RDONLY);
  if (fd == -1) { perror("open"); return; }

  char buff[5];
  char msg[100];
  ssize_t bytes;

  move_fd(fd, 4);

  while((bytes = read(fd, buff, sizeof buff - 1)) > 0) {
    buff[bytes] = '\0';

    snprintf(msg, sizeof msg, "Bytes lidos: %zd | texto recebido %s\n", bytes, buff);

    ssize_t w = write(STDOUT_FILENO, msg, strlen(msg));
    if (w == -1) { perror("write"); break; }
    if (w != strlen(msg)) {
      fprintf(stderr, "parcial writing %zd bytes", w);
    }
  }

  if (bytes == -1) perror("read");
  if (close(fd) != 0) perror("close");
}

int main(void)
{
  const char *s = "Writing in screen using write syscall\n";
  write_in_screen(s);
  create_and_write_file(s);

  const char *path = "test.txt";
  read_file(path);
}

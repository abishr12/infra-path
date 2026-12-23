#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main (void) {
  int fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
  dup2(fd, STDOUT_FILENO);
  close(fd);
  printf("fd = %d\n", fd);

  return 0;
}

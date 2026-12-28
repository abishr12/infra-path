#include <stdio.h>
#include <unistd.h>

int main(void) {
  int fd[2];
  pipe(fd);
  int pid = fork();
  
  if (pid == 0) {
    write(fd[1], "hello", 5);
  } else if (pid > 0) {
    close(fd[1]);
    char buffer[6] = {0};
    read(fd[0], buffer, 5);
    printf("%s\n", buffer);
  }

  return 0;
}

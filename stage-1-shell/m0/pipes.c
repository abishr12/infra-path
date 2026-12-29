#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <wait.h>

extern char **environ;

int main(void) {
  int fd[2];
  pipe(fd);
  int pid = fork();
  
  if (pid == 0) {

    close(fd[1]);
    dup2(fd[0], STDIN_FILENO);
    close(fd[0]);

    char *args[] = {"/usr/bin/wc", "-c", NULL};
    execve(args[0], args, environ);

  } else if (pid > 0) {
    int pid2 = fork();
    if (pid2 == 0) {
      close(fd[0]);
      dup2(fd[1], STDOUT_FILENO);
      close(fd[1]);
      char *args[] = {"/bin/echo", "hello", NULL};
      execve(args[0], args, environ);
    } else if (pid2 > 0) {
      close(fd[0]);
      close(fd[1]);
      waitpid(pid, NULL, 0);
      waitpid(pid2, NULL, 0);
    }
  }

  return 0;
}

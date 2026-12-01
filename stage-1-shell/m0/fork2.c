#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>


int main (void)  {
  pid_t pid = fork();

  if (pid == 0) {
    // child
    printf("child: my pid is %d, my parent is %d\n", getpid(), getppid());
    exit(42);
  }

  // parent
  int status;
  waitpid(pid, &status, 0);
  printf("parent: child %d finished with exit status %d\n", pid, WEXITSTATUS(status));

  return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>


int main (void)  {
  pid_t pid = fork();

  if (pid == 0) {
    // child: become "ls -l"
    char *args[] = {"lss", "-l", NULL};
    execvp(args[0], args);
    perror("exec failed");
    exit(1);
  }

  int status;
  waitpid(pid, &status, 0);
  printf("parent: child finished with exit status %d\n", WEXITSTATUS(status));
  return 0;

}

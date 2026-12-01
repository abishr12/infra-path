#include <stdio.h>
#include <unistd.h>


int main (void)  {
  printf("before fork: my pid is %d\n", getpid());

  pid_t pid = fork();

  printf("after fork: fork returned %d, my pid is %d\n", pid, getpid());
}

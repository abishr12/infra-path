#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define MAXLINE 1024
#define MAXARGS 64

int main (void)  {
  char line[MAXLINE];
  char *args[MAXARGS];

  while (1) {
    printf("mini> ");
    fflush(stdout);

    if (fgets(line, sizeof line, stdin) == NULL)
      break;

    int n = 0;
    char *word = strtok(line, " \t\n");

    while (word != NULL && n < MAXARGS - 1) {
      args[n++] = word;
      word = strtok(NULL, " \t\n");
    }
    args[n] = NULL;

    if (n == 0) continue;

    if (strcmp(args[0], "exit") == 0) break;

    if (strcmp(args[0], "cd") == 0) {
      char *path = args[1] ? args[1] : getenv("HOME");
      if (chdir(path) == -1) {
        perror("cd");
      }
      continue;
    }

    pid_t pid = fork();

    if (pid == 0) {
      execvp(args[0], args);
      perror(args[0]);
      exit(127);
    }

    int status;
    waitpid(pid, &status, 0);
  }

  printf("\n");
  return 0;
}

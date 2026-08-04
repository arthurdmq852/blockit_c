#include <stdio.h>
#include <stdlib.h>
#define LOCALHOST "127.0.0.1"
#define RED     "\033[31m"
#define RESET   "\033[0m"

int main()
{
  char userInput[30];

  printf("Enter the link of the website you want to block: ");

  if (scanf("%s", userInput) != 1)
  {
    fprintf(stderr, "Failed to read input \n");
    return 0;
  }

  printf("\n");
  
  FILE *fptr = fopen("/etc/hosts", "a");
  if (fptr == NULL)
  {
    perror("fopen");
    fprintf(stderr, "Are you running this with sudo?\n");
    return 0;
  }

  fprintf(fptr, LOCALHOST "%29s\n", userInput);
  printf("The line " LOCALHOST " " RED "%s" RESET " has been add!\n\n", userInput);
  fclose(fptr);

  system("cat /etc/hosts");
  system("resolvectl flush-caches");
  return 0;
}

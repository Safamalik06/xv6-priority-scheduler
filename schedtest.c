#include "types.h"
#include "stat.h"
#include "user.h"

int
main(void)
{
  int pid;
  int i;
  volatile int j;

  pid = fork();

  if(pid == 0){
    setpriority(5);
    for(i = 0; i < 5; i++){
      for(j = 0; j < 1000000; j++);
      printf(1, "Process A: Round %d\n", i + 1);
    }
    exit();
  }

  pid = fork();

  if(pid == 0){
    setpriority(5);
    for(i = 0; i < 5; i++){
      for(j = 0; j < 1000000; j++);
      printf(1, "Process B: Round %d\n", i + 1);
    }
    exit();
  }

  wait();
  wait();

  printf(1, "Equal priority test completed\n");
  exit();
}

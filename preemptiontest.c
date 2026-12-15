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
    setpriority(9);
    printf(1, "High priority process sleeping\n");
    sleep(1);

    printf(1, "High priority process woke up\n");

    for(i = 0; i < 2; i++){
      for(j = 0; j < 1000000; j++);
    }

    printf(1, "High priority process finished\n");
    exit();
  }

  pid = fork();

  if(pid == 0){
    setpriority(2);
    printf(1, "Low priority process started\n");

    for(i = 0; i < 50; i++){
      for(j = 0; j < 1000000; j++);
    }

    printf(1, "Low priority process finished\n");
    exit();
  }

  wait();
  wait();

  printf(1, "Preemption test completed\n");
  exit();
}

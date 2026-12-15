#include "types.h"
#include "stat.h"
#include "user.h"

int
main(void)
{
  int p[2];
  int pid;
  int i;
  volatile int j;
  char start[2] = {'g', 'o'};

  pipe(p);

  pid = fork();

  if(pid == 0){
    close(p[1]);
    setpriority(2);
    read(p[0], start, 1);
    close(p[0]);

    for(i = 0; i < 5; i++){
      for(j = 0; j < 1000000; j++);
    }

    printf(1, "Low priority process finished: %d\n", getpriority());
    exit();
  }

  pid = fork();

  if(pid == 0){
    close(p[1]);
    setpriority(9);
    read(p[0], start, 1);
    close(p[0]);

    for(i = 0; i < 5; i++){
      for(j = 0; j < 1000000; j++);
    }

    printf(1, "High priority process finished: %d\n", getpriority());
    exit();
  }

  close(p[0]);
  write(p[1], start, 2);
  close(p[1]);

  wait();
  wait();

  printf(1, "Different priority test completed\n");
  exit();
}

#include "types.h"
#include "stat.h"
#include "user.h"

int
main(void)
{
  int oldpriority;

  printf(1, "Priority Scheduler Test\n");

  oldpriority = getpriority();
  printf(1, "Default priority: %d\n", oldpriority);

  if(setpriority(8) == 0)
    printf(1, "Priority changed to: %d\n", getpriority());
  else
    printf(1, "Priority change failed\n");

  if(setpriority(11) == -1)
    printf(1, "Invalid priority rejected successfully\n");
  else
    printf(1, "Invalid priority was accepted\n");

  printf(1, "Final priority: %d\n", getpriority());

  exit();
}

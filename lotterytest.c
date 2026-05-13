#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "kernel/pstat.h"
#include "user/user.h"
int
main(void)
{
  int pids[3];
  int tickets[3] = {30, 20, 10};
  struct pstat before;
  struct pstat after;

printf("Lottery Scheduler Test\n");
  for(int i = 0; i < 3; i++){
    int pid = fork();

 if(pid == 0){
     settickets(tickets[i]);
      volatile int x = 0;

  while(1){
    x++;
 if(x > 10000000)
    x = 0;
    }
 } else {
  pids[i] = pid;
  }
}
pause(20);
getpinfo(&before);
pause(100);
getpinfo(&after);

printf("Process\tPID\tTickets\tTicks\n");
for(int j = 0; j < 3; j++){
  int before_ticks = 0;
  int after_ticks = 0;

for(int i = 0; i < NPROC; i++){
  if(before.inuse[i] && before.pid[i] == pids[j])
  before_ticks = before.ticks[i];
  if(after.inuse[i] && after.pid[i] == pids[j])
  after_ticks = after.ticks[i];
  }

printf("%d\t%d\t%d\t%d\n", j+1, pids[j], tickets[j], after_ticks - before_ticks);
}

for(int i = 0; i < 3; i++){
 kill(pids[i]);
 wait(0);
}

exit(0);
}

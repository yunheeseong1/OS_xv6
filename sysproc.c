#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"

int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}


int
sys_setnice(void)
{
    int pid, nice;

    // 첫 번째 인자(pid) 꺼내오기
    if (argint(0, &pid) < 0)
        return -1;
        
    // 두 번째 인자(nice) 꺼내오기
    if (argint(1, &nice) < 0)
        return -1;
        
    // nice 값이 0~10 사이가 아니면 -1 반환 [cite: 400, 428]
    if (nice < 0 || nice > 10)
        return -1;

    // 커널 호출
    return setnice(pid, nice);
}

int
sys_getnice(void)
{
    int pid;

    // 유저 스택에서 첫 번째 인자(pid) 꺼내오기
    if (argint(0, &pid) < 0)
        return -1;
        
    // 커널 호출
    return getnice(pid);
}

int
sys_ps(void)
{
    return ps(); //
}
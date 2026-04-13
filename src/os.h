#ifndef OS_H
#define OS_H

#include "platform.h"
#include "uart.h"
#include "rvdef.h"
#include "riscv.h"

// 输出api
int printf(const char* s, ...);     //打印至串口
void panic(const char* s);          //打印s，然后死循环


void mem_layout();

// 动态内存api
void page_init();
void* page_alloc(int n);            //分配n个page
void page_free(void *ptr);          //free page

// 任务相关api
void sched_init(void);
int schedule(void);

int task_create(void (*start_routine)(void));
void task_yield(void);
void task_delay(volatile int count);

// trap(异常和中断)相关api
void trap_init(void);

void plic_init(void);               // 初始化（使得当前hart可以响应uart中断）
int plic_claim();                   // 从claim寄存器读取当前的中断源（可能没有）
void plic_complete(int irq);        // 中断响应完成后往complete写中断源id

// 时钟中断api
void timer_init();

// 自旋锁api
void spinlock_init(SpinLock *lock);
void spinlock_lock(SpinLock *lock);
void spinlock_unlock(SpinLock *lock);

// 软件定时器相关api
Timer *timer_create(void (*handler)(void *arg), void *arg, uint32 timeout);
void timer_delete(Timer *timer);

// sh
void sh_entry(void);
void parse_cmd();

#endif
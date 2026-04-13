/**
 * 使用mscratch保存当前任务的上下文基址
 * 调用switch_to切换任务，参数是下个任务的上下文地址
 */

#include "os.h"

#define MAX_TASKS           10          // 最大任务数
#define TASK_STACK_SIZE     1024        // 任务的栈大小

// 每个任务1KB的任务栈（16字节对齐）
uint8 __attribute__((aligned(16))) task_stack[MAX_TASKS][TASK_STACK_SIZE];  // 任务栈
TaskContext task_ctxs[MAX_TASKS];       // 任务上下文

static int _top = 0;        // 当前可用的任务idx，默认不循环，即一直递增，不考虑任务终止的情况
static int _curr = -1;      // 当前的任务idx，可以循环


/**
 * @brief 切换至下一个任务
 * @note 该函数实现在entry.S中
 * 
 * @param next 下一个任务的上下文地址
 */
extern void switch_to(TaskContext *next);

/** 初始化调度器，即设定mscratch为0 */
void sched_init()
{
    w_mscratch(0);

    w_mie(r_mie() | MIE_MSIE);              // 打开软件中断
    w_mstatus(r_mstatus() | MSTATUS_MIE);   // 打开全局中断
}

/** 任务调度入口，调用switch_to切换到下一个task */
int schedule()
{
    //如果当前无任务
    if (_top <= 0)
    {
        panic("No task in queue\n");
        return -1;
    }
    _curr = (_curr + 1) % _top;
    switch_to(&task_ctxs[_curr]);

    // 若切换成功，只会在下一轮切回该任务时达到此处，然后向上返回
    return 0;
}

/**
 * @brief 创建任务
 * 
 * @param start_routine 该任务的入口
 * @return int 是否创建成功
 */
int task_create(void (*start_routine)(void))
{
    if (_top >= MAX_TASKS)      // 任务满了
        return -1;

    /** 在上下文中记录该任务的栈和pc */
    task_ctxs[_top].sp = (reg_t)task_stack[_top];
    task_ctxs[_top].pc = (reg_t)start_routine;
    _top++;
    
    return 0;
}


/**
 * @brief 任务主动放弃cpu，切下一个任务
 * @details 通过触发一个软件中断实现
 */
void task_yield()
{
    *(uint32 *)CLINT_MSIP(r_mhartid()) = 1;
}

/** 简单的任务延时函数 */
void task_delay(volatile int count)
{ 
	count *= 5000000;
	while (count--);
}

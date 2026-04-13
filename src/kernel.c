#include "os.h"


void kernel_start()
{
    uart_init();        // 初始化uart串口
    uart_puts("Hello szf\n\n");

    page_init();        // 初始化heap区用于动态分配内存
    trap_init();        // 设置中断地址（将trap_vector地址写入mtvec）
    sched_init();       // 初始化调度器（mscratch写0，打开软件中断）
    plic_init();        // 初始化hart0中断（可以接收uart的中断）
    timer_init();       // 开启时钟中断，间隔为1s

    task_create(sh_entry);  // 准备任务
    schedule();             // 切换到第一个任务

    // 不会走到这里
    while (1) 
        continue;
}



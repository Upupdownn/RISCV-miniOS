#include "os.h"

/** trap的总入口函数 */
extern void trap_vector(void);      // 该函数位于entry.S中

/** 时钟中断的响应函数 */
extern void timer_handler(void);

/** 设置mtvec地址为trap_vector */
void trap_init()
{
    w_mtvec((reg_t)trap_vector);
}

/** 响应外部中断 */
void external_interrupt_handler()
{
    /** 拿到中断源id */
	int irq = plic_claim();     

    /** 根据不同的id调用对应的处理函数 */
    switch (irq)
    {
    case 0:             // 这个中断源不可用
        printf("No interrupt!\n");
        break;
    case UART_IRQ:      // uart中断
        uart_intr();
        break;
    default:            // 后续可补充其他中断
        printf("Unknown interrupt irq = %d\n", irq);
        break;
    }
	
    /** 向PLIC回写中断源表示cpu已经处理该中断 */
	if (irq)
		plic_complete(irq);
}

/**
 * @brief trap的实际处理函数，由trap_vector调用
 * 
 * @param mepc trap返回地址
 * @param mcause trap类型
 * @return reg_t 新的trap返回地址
 */
reg_t trap_handler(reg_t mepc, reg_t mcause)
{
    reg_t cause_intr = mcause & MCAUSE_MASK_INTR;       // 中断 or 异常
    reg_t cause_code = mcause & MCAUSE_MASK_ECODE;      // trap类型，参考riscv技术手册

    if (cause_intr)     // 中断
    {
        switch (cause_code)
        {
        case 3:         // 软件中断，在此项目中用于协作式任务调度
            *(uint32 *)CLINT_MSIP(r_mhartid()) = 0;     // 清除中断位
            schedule();                                 // 任务调度
            break;
        case 7:         // 硬件时钟中断，在此项目中用于时间片任务调度
            timer_handler();
            break;
        case 11:        // 外部中断，在此项目中主要处理uart收到数据
            external_interrupt_handler();
            break;
        default:
            printf("INTR: Unknown, Code = %d\n", cause_code);
            break;
        }
    }
    else                // 异常
    {
        switch (cause_code)
        {
        case 2:
            printf("Exception: illegal instruction\n");
            break;
        case 7:
            printf("Exception: address access fault\n");
            break;
        default:
            printf("Exception: Unknown, Code = %d\n", cause_code);
            break;
        }
        panic("because exception, can't go on!!\n");
    }

    return mepc;
}
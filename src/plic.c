#include "os.h"

/** PLIC初始化，配置uart的中断 */
void plic_init()
{
    /**
     * 外部中断的设置需要从中断源本身，PLIC和hart三方面出发，按照下面流程：
     *      0.中断源是否产生中断：配置中断源本身，如uart设定收到数据产生中断（不在这里配置）
     *      1.中断是否能被PLIC响应：配置优先级
     *      2.中断是否能发往hart：配置hart对各个中断源的使能
     *      3.中断是否能发送成功：配置hart对中断优先级的阈值
     *      4.中断是否能被hart接收：配置hart的中断使能和外部中断使能
     */
    uint32 hart = r_tp();       // 获取当前hartid

    // 配置uart0中断优先级
    *(uint32 *)PLIC_PRIORITY(UART_IRQ) = 1;     // 最低优先级（0则禁用了）

    // 使当前hart可以接收该中断源
    *(uint32 *)PLIC_MENABLE(hart, UART_IRQ) = (1 << (UART_IRQ % 32));

    // 配置hart阈值，当前hart可以接收所有优先级中断
    *(uint32 *)PLIC_MTHRESHOLD(hart) = 0;

    // 打开当前hart的外部中断和全局中断使能
    w_mie(r_mie() | MIE_MEIE);
	w_mstatus(r_mstatus() | MSTATUS_MIE);
}

/** 从claim寄存器读取当前的中断源，返回0表示无中断 */
int plic_claim()
{
    uint32 hart = r_tp();
	int irq = *(int *)PLIC_MCLAIM(hart);
	return irq;
}

/** 中断响应完成后往complete写中断源id */
void plic_complete(int irq)
{
    int hart = r_tp();
	*(uint32 *)PLIC_MCOMPLETE(hart) = irq;
}


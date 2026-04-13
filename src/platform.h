#ifndef __PLATFORM_H
#define __PLATFORM_H
/**
 * 硬件平台层面的宏定义
 */

#define MAXNUM_CPU 8                // 8个hart

#define RAM_LEN (1 << 27)           // 可用的ram（内存）大小：128MB

#define STACK_ALIGN 0x10            //栈对齐(16B)

#define REG_BYTES 4                 //寄存器字节数
#define REG_BITS 32                 //寄存器位数
#define N_ARG_REG 8                 //参数寄存器个数

#define REG_PER_STACK (STACK_ALIGN / REG_BYTES)     //每个stack block（16B）可以放几个寄存器的值

// UART
#define UART_BASE   0x10000000L         //UART寄存器在qemu中的映射地址
#define UART_IRQ    10                  // uart的中断源id

// PLIC 外部中断控制器
#define PLIC_BASE                   0x0c000000L         // PLIC的映射地址
#define PLIC_PRIORITY(id)           (PLIC_BASE + (id) * 4)
#define PLIC_PENDING(id)            (PLIC_BASE + 0x1000 + ((id) / 32) * 4)
#define PLIC_MENABLE(hart, id)      (PLIC_BASE + 0x2000 + (hart) * 0x80 + ((id) / 32) * 4)
#define PLIC_MTHRESHOLD(hart)       (PLIC_BASE + 0x200000 + (hart) * 0x1000)
#define PLIC_MCLAIM(hart)           (PLIC_BASE + 0x200004 + (hart) * 0x1000)
#define PLIC_MCOMPLETE(hart)        (PLIC_BASE + 0x200004 + (hart) * 0x1000)

// CLINT 本地中断控制器
#define CLINT_BASE                  0x2000000L
#define CLINT_MSIP(hartid)          (CLINT_BASE + 4 * (hartid))             // 软件中断位
#define CLINT_MTIMECMP(hartid)      (CLINT_BASE + 0x4000 + 8 * (hartid))    // 每个hart一个，64位
#define CLINT_MTIME                 (CLINT_BASE + 0xBFF8)                   // 上电之后自动从0计数，全局唯一
                                                                            // 统一64位
#define CLINT_COUNT_PER_SEC         10000000                                // mtime每秒计数这么多

#endif

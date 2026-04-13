#ifndef UART_H
#define UART_H

#include "platform.h"           // 获取UART_BASE宏
#include "rvdef.h"

#ifndef UART_BASE
#define UART_BASE 0x10000000L
#endif

/**
 * uart定义的寄存器(8个), 一个寄存器8B
 * 可以通过设置LCR让一个寄存器有不同的用处
 * 括号内的RW是说明该寄存器是用于读取还是写入的
 */
//实际读写的两个寄存器
#define THR 0	// Transmit Holding Register (W: 发送/写入)        
#define RHR 0	// Receive Holding Register (R: 接收/读取)

//设置类寄存器
#define IER 1	// Interrupt Enable Register (W), 设置中断寄存器
#define LCR 3	// Line Control Register (W)
#define MCR 4	// Modem Control Register (W)
#define FCR 2	// FIFO Control Register (W)

//配置速率寄存器
#define DLL 0	// LSB of Divisor Latch (W) 低位
#define DLM 1	// MSB of Divisor Latch (W) 高位

//状态类寄存器, 这3个都有对应的设置寄存器
#define ISR 2	// Interrupt Status Register (R)
#define LSR 5	// Line Status Register (R)
#define MSR 6	// Modem Status Register (R)

//保留寄存器
#define SPR 7	// ScratchPad Register

// 获取寄存器地址(基地址 + 偏移量)
#define UART_REG_ADDR(reg) ((volatile uchar *)(UART_BASE + reg))

#define UART_READABLE (*UART_REG_ADDR(LSR) & 0x1)               // 有数据可读
#define UART_WRITABLE (*UART_REG_ADDR(LSR) & (0x1 << 5))        // 可以写入

#define UART_WRITE_REG(reg, value) (*UART_REG_ADDR(reg) = (uchar)(value))   // 写寄存器
#define UART_READ_REG(reg) (*UART_REG_ADDR(reg))                            // 读寄存器

void uart_init();
void uart_putc(char ch);
void uart_puts(const char* str);
int uart_getc(void);
void uart_intr(void);

#endif
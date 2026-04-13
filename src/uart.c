#include "uart.h"

/** uart初始化 */
void uart_init()
{
    // 默认发送/接收不中断，配置0x01将接收设为中断模式
    UART_WRITE_REG(IER, 0x00);

    // 配置波特率（需要查表）
    UART_WRITE_REG(LCR, 1 << 7);    //最高位置1，可访问DLL和DLM寄存器
    UART_WRITE_REG(DLL, 0x03);      //配置38.4k bps的波特率
    UART_WRITE_REG(DLM, 0x00);

    // 恢复访问读写寄存器，同时配置8bit数据，1bit的stop位
    UART_WRITE_REG(LCR, 0x3);
}

/** 通过uart发送字符 */
void uart_putc(char ch)
{
    if (ch == '\r')     // 系统原因，读取进来的没有\n，是以\r换行，但是输出又以\n换行
        ch = '\n';

    // 一直轮询, 直到可写
    while (!UART_WRITABLE)
        continue;
    UART_WRITE_REG(THR, ch);
}

/** 通过uart发送字符串 */
void uart_puts(const char* str)
{
    while (*str != '\0')
        uart_putc(*str++);
}

/** 通过uart读取字符 */
int uart_getc(void)
{
	while (!UART_READABLE)  // 轮询，直到可读
        continue;
	return UART_READ_REG(RHR);
}

/** uart的接收中断函数，将收到的字符输出，即回显 */
void uart_intr(void)
{
    uart_putc((char)uart_getc());
}



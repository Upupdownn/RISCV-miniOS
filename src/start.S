# 该文件的_start是内核的入口，完成hart栈的初始化

# 该文件的任务如下：
#   1. 给每个hart分配栈空间（在.data中）
#   2. 初始化bss section（可能没有）
#   3. 跳转到kernel

#include "platform.h"

.global _start              
.global kernel_start        # 来自kernel.c
.global _bss_start          # 来自ld脚本
.global _bss_end            # 来自ld脚本

.equ STACK_SIZE, 1024       # 内核的栈大小，1KB

.text
_start:
    csrr t0, mhartid        # 获取当前hart的id
    bnez t0, idle           # 不为0则空转

    # 每个hart获取自己的栈顶指针
    la sp, stack_end        # 栈end（高地址，这个地址刚好不在栈内）
    slli t0, t0, 10         # 将t0左移10bit，即hartid * 1024
    sub sp, sp, t0          # 当前hart的栈顶（都是栈的高地址，且sp指的位置刚好不在栈内）

    # 初始化bss section
    la a0, _bss_start
    la a1, _bss_end
    bgeu a0, a1, j_kernel         # if a0 >= a1, 跳到2，即.bss没数据

init_bss:
    sb zero, 0(a0)                # 将a0指向的字节位置写0（x0寄存器的低8位）
    addi a0, a0, 1
    bltu a0, a1, init_bss         # if a0 < a1，则继续初始化

    li t0, 3 << 11 | 1 << 7       # 设置前一个状态为M且MPIE置1
                                  # 因为schedule调用switch_to用到了mret，但第一次不是中断
                                  # mret会恢复到上一个模式（mstatus.MPP）和之前的中断设置（mstatus.MPIE）
    csrs mstatus, t0
    
j_kernel:
    j kernel_start          # 执行内核代码，也可以用tail

idle:
    wfi                     # 避免hart空转（wait for interrupt）
    j idle


.data           # 使用data section放栈内容
.balign 16      # 栈默认16字节对齐，起始地址为0x*******0
stack:
    .skip MAXNUM_CPU * STACK_SIZE       # 8 * 1024 = 8192
stack_end:

.end 

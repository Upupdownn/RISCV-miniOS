.equ REG_SIZE, 4

.macro save_reg        base
    sw ra, 0 * REG_SIZE(\base)
    sw sp, 1 * REG_SIZE(\base)
    # sw gp, 2 * REG_SIZE(\base)            // 全局变量基址（.data等）多个线程共用一个，可以不保存和恢复
    # sw tp, 3 * REG_SIZE(\base)            // 一般用于存储线程上下文基址（这里没用到）不属于线程自己，可以不保存和恢复

    sw t0, 4 * REG_SIZE(\base)
    sw t1, 5 * REG_SIZE(\base)
    sw t2, 6 * REG_SIZE(\base)
    sw t3, 7 * REG_SIZE(\base)
    sw t4, 8 * REG_SIZE(\base)
    sw t5, 9 * REG_SIZE(\base)
    # sw t6, 10 * REG_SIZE(\base)         // t6用于上下文基址寻址，最后单独保存

    sw s0, 11 * REG_SIZE(\base) 
	sw s1, 12 * REG_SIZE(\base) 
	sw s2, 13 * REG_SIZE(\base) 
	sw s3, 14 * REG_SIZE(\base) 
	sw s4, 15 * REG_SIZE(\base) 
	sw s5, 16 * REG_SIZE(\base) 
	sw s6, 17 * REG_SIZE(\base) 
	sw s7, 18 * REG_SIZE(\base) 
	sw s8, 19 * REG_SIZE(\base) 
	sw s9, 20 * REG_SIZE(\base) 
	sw s10, 21 * REG_SIZE(\base)
	sw s11, 22 * REG_SIZE(\base)

    sw a0, 23 * REG_SIZE(\base)
	sw a1, 24 * REG_SIZE(\base)
	sw a2, 25 * REG_SIZE(\base)
	sw a3, 26 * REG_SIZE(\base)
	sw a4, 27 * REG_SIZE(\base)
	sw a5, 28 * REG_SIZE(\base)
	sw a6, 29 * REG_SIZE(\base)
	sw a7, 30 * REG_SIZE(\base)
.endm

.macro restore_reg     base
    lw ra, 0 * REG_SIZE(\base)
    lw sp, 1 * REG_SIZE(\base)
    # lw gp, 2 * REG_SIZE(\base)
    # lw tp, 3 * REG_SIZE(\base)

    lw t0, 4 * REG_SIZE(\base)
    lw t1, 5 * REG_SIZE(\base)
    lw t2, 6 * REG_SIZE(\base)
    lw t3, 7 * REG_SIZE(\base)
    lw t4, 8 * REG_SIZE(\base)
    lw t5, 9 * REG_SIZE(\base)

    lw s0, 11 * REG_SIZE(\base) 
	lw s1, 12 * REG_SIZE(\base) 
	lw s2, 13 * REG_SIZE(\base) 
	lw s3, 14 * REG_SIZE(\base) 
	lw s4, 15 * REG_SIZE(\base) 
	lw s5, 16 * REG_SIZE(\base) 
	lw s6, 17 * REG_SIZE(\base) 
	lw s7, 18 * REG_SIZE(\base) 
	lw s8, 19 * REG_SIZE(\base) 
	lw s9, 20 * REG_SIZE(\base) 
	lw s10, 21 * REG_SIZE(\base)
	lw s11, 22 * REG_SIZE(\base)

    lw a0, 23 * REG_SIZE(\base)
	lw a1, 24 * REG_SIZE(\base)
	lw a2, 25 * REG_SIZE(\base)
	lw a3, 26 * REG_SIZE(\base)
	lw a4, 27 * REG_SIZE(\base)
	lw a5, 28 * REG_SIZE(\base)
	lw a6, 29 * REG_SIZE(\base)
	lw a7, 30 * REG_SIZE(\base)

    lw t6, 10 * REG_SIZE(\base)     // t6必须最后恢复，否则后续寻址会出错
.endm

.text
.global switch_to

// 采用抢占式调度，此时switch_to只需要负责恢复上下文而无需保存当前
// 下一个任务上下文地址在a0，即函数参数
switch_to:
    csrw mscratch, a0           // mscratch指向即将执行的任务的上下文基址

    lw a1, 31 * REG_SIZE(a0)    // 存了下个任务的pc指针
    csrw mepc, a1

    mv t6, a0
    restore_reg t6              // 恢复之后不能修改任务寄存器的值

    mret
    # csrr t0, mepc
    # jr t0

.global trap_vector

// 无论是异常还是中断，都先跳到这里执行
// 首先保存当前的任务上下文（默认已经进入任务调度）
// 准备trap处理函数的参数（mepc，mcause）
// 调用trap_handler（C写的）等待返回，约定返回值为mepc的值
// 修改mepc = trap_handler()，实际可能没有修改
// 恢复上下文，调用mret返回（到mepc位置而不是ra位置）
trap_vector:
    // 保存上下文
    csrrw t6, mscratch, t6
    save_reg t6

    mv t5, t6
    csrr t6, mscratch               // 单独保存t6
    sw t6, 10 * REG_SIZE(t5)

    // 保存当前任务的pc
    csrr a0, mepc
    sw a0, 31 * REG_SIZE(t5)

    csrw mscratch, t5           // 响应trap后还得恢复
                                // 如果该中断是切换任务的时钟中断，则会切换到下一个任务

    // 准备中断处理函数的参数
    csrr a0, mepc
    csrr a1, mcause
    call trap_handler

    // 函数返回
    csrw mepc, a0

    // 恢复上下文并返回
    csrr t6, mscratch
    restore_reg t6

    mret    // 返回至mepc位置

.end

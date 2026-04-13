/**
 * 以下内容参考xv6
 */

#ifndef RISCV_H__
#define RISCV_H__

#include "rvdef.h"


// 读取tp寄存器
static inline reg_t r_tp()
{
	reg_t x;
	asm volatile("mv %0, tp" : "=r" (x) );
	return x;
}

// 读取mhartid
static inline reg_t r_mhartid()
{
	reg_t x;
	asm volatile("csrr %0, mhartid" : "=r" (x) );
	return x;
}

// mstatus寄存器
#define MSTATUS_MPP (3 << 11)		// 0001-1000 0000-0000
#define MSTATUS_SPP (1 << 8)		// 0000-0001 0000-0000

#define MSTATUS_MPIE (1 << 7)		// 0000-0000 1000-0000
#define MSTATUS_SPIE (1 << 5)		// 0000-0000 0010-0000
#define MSTATUS_UPIE (1 << 4)		// 0000-0000 0001-0000

#define MSTATUS_MIE (1 << 3)		// 0000-0000 0000-1000
#define MSTATUS_SIE (1 << 1)		// 0000-0000 0000-0010
#define MSTATUS_UIE (1 << 0)		// 0000-0000 0000-0001

// 读取mstatus寄存器
static inline reg_t r_mstatus()
{
	reg_t x;
	asm volatile("csrr %0, mstatus" : "=r" (x) );
	return x;
}

// 写mstatus寄存器（一般不用自己写，除非是想要关中断）
static inline void w_mstatus(reg_t x)
{
	asm volatile("csrw mstatus, %0" : : "r" (x));
}

// 写mepc，修改中断mret返回的位置
static inline void w_mepc(reg_t x)
{
	asm volatile("csrw mepc, %0" : : "r" (x));
}

// 读mepc
static inline reg_t r_mepc()
{
	reg_t x;
	asm volatile("csrr %0, mepc" : "=r" (x));
	return x;
}

static inline void w_mscratch(reg_t x)
{
	asm volatile("csrw mscratch, %0" : : "r" (x));
}

// 写mtvec，中断发生时，跳转到这个地址
static inline void w_mtvec(reg_t x)
{
	asm volatile("csrw mtvec, %0" : : "r" (x));
}

// mie寄存器掩码
#define MIE_MEIE (1 << 11) 			// external
#define MIE_MTIE (1 << 7)  			// timer
#define MIE_MSIE (1 << 3)  			// software

static inline reg_t r_mie()
{
	reg_t x;
	asm volatile("csrr %0, mie" : "=r" (x) );
	return x;
}

static inline void w_mie(reg_t x)
{
	asm volatile("csrw mie, %0" : : "r" (x));
}

// mcause位掩码
#define MCAUSE_MASK_INTR	(reg_t)0x80000000			// 最高位表示是intr还是expt
#define MCAUSE_MASK_ECODE	(reg_t)0x7FFFFFFF			// 下面的位表示具体哪一类trap

static inline reg_t r_mcause()
{
	reg_t x;
	asm volatile("csrr %0, mcause" : "=r" (x) );
	return x;
}

#endif

/**
 * 定义如下内容：
 *      不同类型的typedef
 *      task的上下文结构体
 *      静态/动态 assert
 *      变参
 */

#ifndef RVDEF_H
#define RVDEF_H

#define NULL                0
#define false               0
#define true                1

typedef int                 int32;
typedef short               int16;

typedef unsigned char       uchar;
typedef uchar               uint8;
typedef unsigned short      uint16;
typedef unsigned int        uint32;
typedef unsigned long long  uint64;

typedef uint32              size_t;
typedef uchar               bool;

typedef uint32              ptr_t;          // 该类型是指针
typedef uint32              reg_t;          // 该类型是寄存器中的值

// 任务上下文结构体
typedef struct TaskContext      // 共保存了31个，即不包括x0
{
    /**
     * 下列寄存器包括：
     *      ra，sp，gp，tp
     *      t0-t6，s0-s11, a0-a7
     *  一个reg_t占4B，offset * 4即对应寄存器在结构体的地址
     */
    //   REG        OFFSET
    reg_t ra;       // 0
	reg_t sp;       // 1

	reg_t gp;       // 2
	reg_t tp;       // 3

	reg_t t0;       // 4
	reg_t t1;       // 5
	reg_t t2;       // 6
    reg_t t3;       // 7
	reg_t t4;       // 8
	reg_t t5;       // 9
	reg_t t6;       // 10

	reg_t s0;       // 11
	reg_t s1;       // 12
	reg_t s2;       // 13
	reg_t s3;       // 14
	reg_t s4;       // 15
	reg_t s5;       // 16
	reg_t s6;       // 17
	reg_t s7;       // 18
	reg_t s8;       // 19
	reg_t s9;       // 20
	reg_t s10;      // 21
	reg_t s11;      // 22

    reg_t a0;       // 23
	reg_t a1;       // 24
	reg_t a2;       // 25
	reg_t a3;       // 26
	reg_t a4;       // 27
	reg_t a5;       // 28
	reg_t a6;       // 29
	reg_t a7;       // 30

	reg_t pc;		// 31
	
} TaskContext;


extern void uart_puts(const char * str);
// msg在该宏中没有用到, 但是编译报错时可以看到msg
// 使用switch将0先占着, 若expr值也为0, 即假, 则编译不通过
#define static_assert(expr, msg) do {switch(0) case 0: case expr: ;} while (0)
// 运行时断言(这里如果expr假理应要死循环或exit)
#define assert(expr, msg) do { if (!(expr)) { uart_puts(msg);} } while (0)

// 使用gcc内置的变参实现
typedef __builtin_va_list   va_list;
#define va_start(va, last)	__builtin_va_start(va, last)
#define va_end(va)	        __builtin_va_end(va)
// 从va当前位置往后解析出一个type类型的变量并返回
#define va_arg(va, type)	__builtin_va_arg(va, type)

// 自旋锁
typedef struct SpinLock
{
    int locked;
} SpinLock;

// 软件定时器
typedef struct Timer
{
	void (*handler)(void *arg);		// 到期后执行该函数
	void *arg;						// handler的参数
	uint32 timeout;					// 到期时间，单位为tick（1s），这里的timeout = 设定的时间 + tick
} Timer;

#endif
#include "os.h"


#define TIMER_INTERVAL CLINT_COUNT_PER_SEC		// 秒为单位的间隔

static uint32 _tick = 0;				// hart级全局的tick数，此项目中以秒为单位增加

#define MAX_TIMER	10					// 最多10个软件定时器
static Timer timer_list[MAX_TIMER];		// 定时器列表
static SpinLock timer_list_lock;		// 对timer_list加锁，可能有多个任务要添加删除定时器


/** 设定timer间隔, 即重载mtimecmp寄存器 */
void timer_load(int interval)
{
	int hart_id = r_mhartid();
	
    // 一定要用64位解引用, 设定当前hart的中断点
	*(uint64 *)CLINT_MTIMECMP(hart_id) = *(uint64 *)CLINT_MTIME + interval;
}

/** 定时器初始化 */
void timer_init()
{
	// 初始化所有的软件定时器
	for (int i = 0; i < MAX_TIMER; i++)
	{
		timer_list[i].handler = NULL;
		timer_list[i].arg = NULL;
		timer_list[i].timeout = 0;
	}

	spinlock_init(&timer_list_lock);

    // 设定时间（即mtimecmp寄存器）
	timer_load(TIMER_INTERVAL);

    // 打开本hart的时间中断和全局中断
	w_mie(r_mie() | MIE_MTIE);
	w_mstatus(r_mstatus() | MSTATUS_MIE);
}

/**
 * @brief 创建一个软件定时器
 * 
 * @param handler 定时器到期后执行的函数
 * @param arg 函数参数
 * @param timeout 到期时间，单位为s
 * @return Timer* 定时器指针
 */
Timer *timer_create(void (*handler)(void *arg), void *arg, uint32 timeout)
{
	/** 参数检查 */
	if (handler == NULL || timeout == 0)
		return NULL;

	/** 在timer_list中找空闲位并设置timer */
	Timer *t = NULL;
	spinlock_lock(&timer_list_lock);
	for (int i = 0; i < MAX_TIMER; i++)
	{
		if (timer_list[i].handler == NULL)
		{
			timer_list[i].handler = handler;
			timer_list[i].arg = arg;
			timer_list[i].timeout = timeout + _tick;		// 按照规定，加上_tick

			t = &timer_list[i];
			break;
		}
	}
	spinlock_unlock(&timer_list_lock);

	return t;
}

/** 删除软件定时器 */
void timer_delete(Timer *timer)
{
	spinlock_lock(&timer_list_lock);
	timer->handler = NULL;
	timer->arg = NULL;
	timer->timeout = 0;
	spinlock_unlock(&timer_list_lock);
}

/** 遍历软件定时器，响应已经到期的并删除 */
static void timer_check()
{
	/**
	 * 注意检查参数，以下情况不能响应：
	 * 		1.刚刚注册timer，handler和arg不为NULL，但timerou为0（没有修改timeout即来了中断）
	 * 		2.user删除timer，timeout到期但handler为空(没有清零timeout即来了中断)
	 */
	for (Timer *t = timer_list; t < timer_list + MAX_TIMER; t++)
	{
		if ((t->timeout != 0) && (_tick >= t->timeout) && (t->handler != NULL))
		{
			t->handler(t->arg);		// 借用了当前task的栈空间
			t->handler = NULL;
			t->arg = NULL;
			t->timeout = 0;
		}
	}

}

/** 硬件定时器的响应函数 */
void timer_handler() 
{
	/**
	 * 到期后完成以下工作
	 * 		1.维护_tick，即自增
	 * 		2.重载mtimecmp
	 * 		3.检查是否有到期的软件定时器
	 * 		4.任务调度（必须最后执行）
	 */
	_tick++;

	timer_load(TIMER_INTERVAL);

	timer_check();		// 响应到期的软件timer
	
	schedule();			// 任务切换
}




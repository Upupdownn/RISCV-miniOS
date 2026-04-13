#include "os.h"

#ifndef BUFFSIZE
#define BUFFSIZE 1024
#endif

static int strcmp(const char *s1, const char *s2);
void test_timer(void);
extern void page_test(void);
extern void print_test();
void test_sched(void);


static char cmd[BUFFSIZE];      // 命令缓冲
static int idx = 0;

/** shell的入口 */
void sh_entry(void)
{
    int ch;
    while (1)
    {
        printf(">>> ");
        while ((ch = uart_getc()) != '\r')
        {
            uart_putc(ch);
            cmd[idx++] = ch;
        }
        uart_putc('\n');
        cmd[idx++] = '\0';
        
        parse_cmd();
    }
}

/** 解析命令行内容 */
void parse_cmd()
{
    idx = 0;
    if (cmd[0] == '\0')
        return;
    else if (strcmp(cmd, "mem") == 0)
        mem_layout();
    else if (strcmp(cmd, "test page") == 0)
        page_test();
    else if (strcmp(cmd, "test printf") == 0)
        print_test();
    else if (strcmp(cmd, "test timer") == 0)
        test_timer();
    else if (strcmp(cmd, "test sched") == 0)
        test_sched();
    else
        printf("command '%s' not found!\n", cmd);
}

/** 字符串比较函数 */
int strcmp(const char *s1, const char *s2)
{
    int i = 0, j = 0;
    while (s1[i] && s2[j])
    {
        if (s1[i] < s2[j])
            return -1;
        else if (s1[i] > s2[j])
            return 1;
        i++;
        j++;
    }
    
    if (!s1[i] && !s2[j])
        return 0;
    else if (!s1[i])
        return -1;
    else
        return 1;
}

/** 软件定时器到期后的响应函数 */
void timer_routine(void *arg)
{
    printf("Timer %d timeout!\n", (int)arg);
}

/** 软件定时器测试函数 */
void test_timer(void)
{
    /** 创建多个软件定时器 */
    timer_create(timer_routine, (void *)1, 1);
    timer_create(timer_routine, (void *)2, 3);
    timer_create(timer_routine, (void *)3, 2);
}

#define DELAY 1000

/** 任务0 */
void task0()
{
    printf("Task 0: Created\n");
    task_yield();

    printf("Task 0: Running...\n");
    while (1)
    {
        printf("Task 0: Running...\n");
        task_delay(DELAY);
    }
}

/** 任务1 */
void task1()
{
    printf("Task 1: Created\n");
    task_yield();

    printf("Task 1: Running...\n");
    while (1)
    {
        printf("Task 1: Running...\n");
        task_delay(DELAY);
    }
}

/** 任务调度测试函数 */
void test_sched(void)
{
    task_create(task0);
    task_create(task1);
}


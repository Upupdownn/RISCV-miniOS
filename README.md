# RISCV-miniOS

> 从零开始实现的轻量级 RISC-V 操作系统内核，重点关注核心操作系统机制，包括内存管理、任务调度、中断处理和设备驱动程序。

## 项目简介

本项目是一个基于 RISC-V 架构 的简易操作系统内核，从零实现操作系统核心机制，运行在 QEMU 模拟环境下。

**内核支持：**

* 基础内存管理（页分配器）
* 协作式 + 抢占式任务调度
* 中断/异常处理（Trap 机制）
* UART 串口驱动
* 软件定时器
* 简易 Shell 交互

## 编译与运行
项目基于 `QEMU` 模拟，且需要 `gcc-riscv` 开发工具链
```bash
make            # 编译
make run        # 运行
make debug      # gdb调试
```

## 系统架构
``` text
+----------------------+
|      User Shell      |
+----------------------+
           ↓
+----------------------+
|    Task Scheduler    |
+----------------------+
           ↓
+----------------------+
|   Trap / Interrupt   |
+----------------------+
           ↓
+----------------------+
|  Timer / PLIC / UART |
+----------------------+
           ↓
+----------------------+
|   Memory Management  |
+----------------------+
```

## 核心模块
### 1. 内存管理
* 基于 4KB 页管理
* 使用 PageStat 记录分配状态
* 支持连续页分配与释放
核心接口实现：
```C
void page_init();
void* page_alloc(int n);
void page_free(void *ptr);
```

### 2. 任务调度
* 支持最多 10 个任务
* 基于上下文切换（TaskContext）
* 支持时间片轮转调度
* 支持协作式调度（任务主动放弃 `CPU`）

### 3. Trap 中断
支持：
* 软件中断（任务切换）
* 时钟中断（调度 + timer）
* 外部中断（UART）

### 4. 定时器（Timer）
* 基于 CLINT 硬件定时器
* 支持软件定时器注册

### 5. UART 串口驱动
* 基于内存映射 IO
* 支持中断接收

### 6. 自旋锁
使用 `gcc` 编译器的内置实现
```C
while (__sync_lock_test_and_set(&lock->locked, 1));
```

### 7. Shell 交互系统
支持命令：
```bash
mem
test page
test printf
test timer
test sched
```
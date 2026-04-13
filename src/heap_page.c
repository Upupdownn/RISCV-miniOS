#include "os.h"

/**
 * 以下变量均定义在mem.S中
 * 
 * 在mem.S中，大写的符号指向.rodata，即放实际内存区域地址的位置
 * 但是在C语言中，定义一个变量，symtab中存放该变量的符号和地址
 * 因此实际在用到该变量时，默认完成了一次解引用操作（*ptr）
 * 所以在这里大写的符号声明为uint32，使用时也会解引用得到真正的内存区域地址
 */
extern uint32 MEM_START;
extern uint32 MEM_END;

extern uint32 HEAP_SIZE;
extern uint32 HEAP_START;
extern uint32 BSS_END;
extern uint32 BSS_START;
extern uint32 DATA_END;
extern uint32 DATA_START;
extern uint32 RODATA_END;
extern uint32 RODATA_START;
extern uint32 TEXT_END;
extern uint32 TEXT_START;

static uint32 _heap_start;      //对齐后的heap起始地址
static uint32 _alloc_start;     //可分配的起始地址
static uint32 _alloc_end;       //可分配的end地址

static uint32 _n_pages;                 //heap所有的page数
static uint32 _n_reserved_pages;        //保存page stat信息的page数
static uint32 _n_allocable_pages;       //可分配的page数

#define PAGE_SIZE 4096          //page大小 4KB
#define PAGE_ALIGN 0x1000       //page按4K对齐

/** 每个page有一个PageStat */
typedef struct PageStat 
{
    uint8 flags;        // 使用位记录page的信息
} PageStat;

enum PageFlags
{
    PAGE_ALLOCATED = 1,     // 0001 该位置1表示page被分配了
    PAGE_LAST = 2           // 0010 该位置1表示是最后一个page
};

/** 判断一个page是否没有被分配 */
static inline bool _is_free(PageStat *page_stat)
{
    if (page_stat->flags & PAGE_ALLOCATED)
        return false;
    else
        return true;
}

/** 判断一个page是否是最后一个分配的page */
static inline bool _is_last(PageStat *page_stat)
{
    if (page_stat->flags & PAGE_LAST)
        return true;
    else
        return false;
}

/** 将地址按PAGE_ALIGN对齐 */
static inline uint32 _align_page(uint32 addr)
{
    return (addr + PAGE_ALIGN - 1) & ~(PAGE_ALIGN - 1);
}

/** @brief 堆内存按page初始化 */
void page_init()
{
    _heap_start = _align_page(HEAP_START);    //16B对齐后的heap起点

    _n_pages = (HEAP_START + HEAP_SIZE - _heap_start) / PAGE_SIZE;  // 多少个page
    _n_reserved_pages = RAM_LEN / (PAGE_SIZE * PAGE_SIZE);          // 放page_stat的page
    _n_allocable_pages = _n_pages - _n_reserved_pages;              // 可用于分配的page
    _alloc_start = _heap_start + _n_reserved_pages * PAGE_SIZE;     // 可分配page的起始地址
    _alloc_end = _alloc_start + _n_allocable_pages * PAGE_SIZE;     // 可分配page的终止地址

    /** 初始化所有page的page_stat */
    PageStat *page_stat = (PageStat *)_heap_start;
    for (int i = 0; i < _n_allocable_pages; i++)
    {
        page_stat->flags = 0;
        page_stat++;
    }
}

/**
 * @brief 堆内存按page连续分配
 * 
 * @param n 要分配的page数
 * @return void* 返回起始地址
 */
void* page_alloc(int n)
{
    PageStat *pg_stats = (PageStat *)_heap_start;
    int index = -1;

    /** 遍历，先找到一个空闲的page */
    for (int i = 0; i <= _n_allocable_pages - n; i++)
    {
        if (!_is_free(&pg_stats[i]))    //找到当前是free的第一个page
            continue;
        
        /** 查看从该page开始是否有n个空闲的page */
        int j = 1;
        for (j = 1; j < n; j++)     //再找n - 1个free的page
        {
            if (!_is_free(&pg_stats[i + j]))
                break;
        }

        /** 根据j检查是否找到 */
        if (j < n)          // 没找到，需要继续
            i += j;
        else                // 找到了
        {
            index = i;
            break;
        }   
    }

    /** 分配失败 */
    if (index == -1)
        return NULL;

    /** 分配成功，将index开始的n个page的flag初始化 */
    for (int i = 0; i < n; i++)
        pg_stats[index + i].flags = PAGE_ALLOCATED;
    pg_stats[index + n - 1].flags |= PAGE_LAST;

    /** 返回page的起始地址 */
    return (void *)(_alloc_start + index * PAGE_SIZE);
}

/**
 * @brief 释放申请的堆区内存
 * @note 会从给定的page起始开始释放，直到分配的最后一个page
 * 
 * @param ptr page的起始地址
 */
void page_free(void *ptr)
{
    /** 检查参数 */
    if (ptr == NULL || (uint32)ptr >= _alloc_end || (uint32)ptr < _alloc_start)
        return;

    /** 根据起始地址定位到对应的stat */
    PageStat *pg_stats = (PageStat *)_heap_start + ((uint32)ptr - _alloc_start) / PAGE_SIZE;

    /** 根据stat信息，将起始到最后一个分配的page都释放（即清空stat） */
    while(!_is_free(pg_stats) && !_is_last(pg_stats))
    {
        pg_stats->flags = 0;
        pg_stats++;
    }
    pg_stats->flags = 0;
}

/** @brief 打印内存空间的布局 */
void mem_layout()
{
    printf("mem:        %p - %p\n\n", MEM_START, MEM_END);
    printf(".text:      %p - %p\n", TEXT_START, TEXT_END);
    printf(".rodata:    %p - %p\n", RODATA_START, RODATA_END);
    printf(".data:      %p - %p (hart stack in here)\n", DATA_START, DATA_END);
    printf(".bss:       %p - %p\n", BSS_START, BSS_END);
    printf("heap:       %p - %p\n", HEAP_START, HEAP_START + HEAP_SIZE);
}

/** @brief 测试页的分配与释放 */
void page_test(void)
{
    uart_puts("----- 测试页的分配与释放 -----\n");

    // page_init();
    printf("heap信息: \n");
    printf("\t未对齐的heap: %p - %p, size: %dMB\n", HEAP_START, HEAP_START + HEAP_SIZE, HEAP_SIZE / 1024 / 1024);
    printf("\t对齐的heap_start: %p\n", _heap_start);
    printf("\tpage信息: 共%d, 保留%d, 可分配%d\n", _n_pages, _n_reserved_pages, _n_allocable_pages);
    printf("\t可分配page地址: %p - %p\n", _alloc_start, _alloc_end);

    printf("测试page分配\n");
    void *p1 = page_alloc(1);
    printf("\t分配了1个page: %p\n", p1);
    assert((uint32)p1 == _alloc_start, "地址不一致\n");

    void *p2 = page_alloc(2);
    printf("\t分配了2个page: %p\n", p2);
    assert((uint32)p2 == _alloc_start + PAGE_SIZE, "地址不一致\n");

    void *p3 = page_alloc(3);
    printf("\t分配了3个page: %p\n", p3);
    assert((uint32)p3 == (uint32)p2 + PAGE_SIZE * 2, "地址不一致\n");

    page_free(p2);
    printf("free掉第二次分配的两个page\n");

    void *p5 = page_alloc(5);
    printf("\t分配5个page: %p\n", p5);
    assert((uint32)p5 == (uint32)p3 + PAGE_SIZE * 3, "地址不一致");

    void *p2_ = page_alloc(2);
    printf("\t分配2个page: %p\n", p2_);
    assert(p2 == p2_, "起始位置与期望不一致\n");

    uart_puts("----- 测试完成 -----\n");
}
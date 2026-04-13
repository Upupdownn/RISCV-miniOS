#include "os.h"

/**
 * s是格式化字符串
 * 先将s的%占位符解析，最终的输出字符串放在out里面
 * 支持%d, %p, %x, %s, %c(都提升为4B)
 * 
 * ret:返回写入的字节数（不包括\0），最多写入n-1个字节
 */
static int _vsnprintf(char *str, size_t n, const char *format, va_list va)
{
    if (str == NULL || format == NULL || n == 0)
        return -1;

    size_t pos = 0;
    bool format_parse = false;
    for (; *format; format++)    //不管是否写入，都会完整遍历s
    {
        if (format_parse)
        {
            switch (*format)
            {
            case 'd':
            {
                int32 num = va_arg(va, int32);
                if (num < 0)        //取绝对值，负数写入-号
                {
                    num = -num;
                    if (pos < n - 1)
                        str[pos++] = '-';
                }
                
                int digits = 1;
                for (int n = num; n /= 10; )
                    digits++;

                for (int i = pos + digits - 1, curr = pos; i >= curr; i--)   //低->高位转换成字符，写入str
                {
                    if (i < n - 1)
                    {
                        str[i] = '0' + num % 10;
                        pos = i + 1 > pos ? i + 1 : pos;
                    }
                    num /= 10;
                }
                break;
            }
            case 'p':       //输出地址
                if (pos < n - 1) str[pos++] = '0';
                if (pos < n - 1) str[pos++] = 'x';
            case 'x':       //输出16进制
            {
                int32 num = va_arg(va, int32);
                for (int i = sizeof(num) * 2 - 1; i >= 0; i--)
                {
                    int hex = (num >> (i * 4)) & 0xF;   //hex = 0 - 15
                    if (pos < n - 1)
                        str[pos++] = hex < 10 ? '0' + hex : 'A' + hex - 10;
                }
                break;
            }
            case 'c':
                if (pos < n - 1)
                    str[pos++] = (char)va_arg(va, int);
                break;
            case 's':
            {
                const char * s = va_arg(va, const char*);
                while (*s)
                {
                    if (pos < n - 1)
                        str[pos++] = *s++;
                }
                break;
            }
            default:
                if (pos < n - 1) str[pos++] = *format;
                break;
            }
            format_parse = false;
        }
        else if (*format == '%')
            format_parse = true;
        else
            if (pos < (n - 1)) str[pos++] = *format;
    }
    str[pos] = '\0';    //pos最大为n-1

    return pos;
}

#define OUT_BUFFSIZE 1024
static char out_buf[OUT_BUFFSIZE];

static int _vprintf(const char *format, va_list va)
{
    int ret;

    ret = _vsnprintf(out_buf, OUT_BUFFSIZE, format, va);
    if (ret > 0)
        uart_puts(out_buf);

    return ret;
}

int printf(const char *format, ...)
{
    int ret;

    va_list va;
    va_start(va, format);
    ret = _vprintf(format, va);
    va_end(va);

    return ret;
}

void panic(const char *msg)
{
    printf("panic: %s\n", msg);
    while (1)
        continue;
}

void print_test()
{
    uart_puts("----- In print_test() -----\n");

    assert(printf("print(不带占位符)\n") == 23, "printf返回值不一致!!!\n");
    assert(printf("print num: %d\n", 100) == (12 + 3), "printf返回值不一致!!!\n");
    assert(printf("print ptr: %p\n", 0x1000) == (12 + 10), "printf返回值不一致!!!\n");
    assert(printf("print hex: %x\n", 0xffff) == (12 + 8), "printf返回值不一致!!!\n");
    assert(printf("print char: %c\n", 'a') == (13 + 1), "printf返回值不一致!!!\n");
    assert(printf("print str: %s\n", "test msg") == (12 + 8), "printf返回值不一致!!!\n");
    printf("print all type: %d, %p, %x, %c, %s\n", 100, 0xFFFF, 0x1000, 'A', "Hello");

    uart_puts("----- exit print_test() -----\n");

    return;
}
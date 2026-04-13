# 由上至下为期望的内存布局（高地址 --> 低地址）
# 将linker中定义在symtab中的条目的值存在rodata里，用label访问（label是地址，需要解引用）

.global MEM_START
.global MEM_END

# 实际是在page.c中用到了
# 不定义这些label在c中也可以访问
.global HEAP_SIZE

.global HEAP_START
.global BSS_END

.global BSS_START
.global DATA_END

.global DATA_START
.global RODATA_END

.global RODATA_START
.global TEXT_END

.global TEXT_START


.section .rodata
MEM_END:        .word   _memory_end
MEM_START:      .word   _memory_start

HEAP_SIZE:      .word   _heap_size
HEAP_START:     .word   _heap_start
BSS_END:        .word   _bss_end
BSS_START:      .word   _bss_start
DATA_END:       .word   _data_end
DATA_START:     .word   _data_start
RODATA_END:     .word   _rodata_end
RODATA_START:   .word   _rodata_start
TEXT_END:       .word   _text_end
TEXT_START:     .word   _text_start

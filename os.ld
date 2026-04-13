OUTPUT_ARCH( riscv )

/*只是说明入口，并不决定布局*/
ENTRY( _start )

/*给内存划分区域*/
MEMORY
{
    RAM : org = 0x80000000, len = 128M
}

/*控制section的布局*/
SECTIONS
{
    .text :
    {
        _text_start = .;
        ./build/start.o(.text)
        *(.text);
        _text_end = .;
    } >RAM

    .rodata :
    {
        _rodata_start = .;
        *(.rodata);
        _rodata_end = .;
    } >RAM

    .data :
    {
        _data_start = .;
        *(.data);
        _data_end = .;
    } >RAM

    .bss :
    {
        _bss_start = .;
        *(.bss);
        _bss_end = .;
    } >RAM

    _memory_start = ORIGIN(RAM);
    _memory_end = _memory_start + LENGTH(RAM);

    _heap_start = _bss_end;
    _heap_end = _memory_end;
    _heap_size = _heap_end  - _heap_start;
}
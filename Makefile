BUILD_DIR = ./build
SRC_DIR = ./src

TARGET = ${BUILD_DIR}/kernel
.DEFAULT_GOAL = ${TARGET}

CC = riscv64-unknown-elf-gcc
CDEFS +=
CFLAGS = -fno-builtin -march=rv32g -mabi=ilp32 -g -Wall
LDFLAGS = -nostdlib
LDFILE = ./os.ld

QEMU = qemu-system-riscv32
QFLAGS = -nographic -smp 1 -machine virt -bios none

GDB = gdb-multiarch
OBJDUMP = riscv64-unknown-elf-objdump

# 源文件和目标文件list
SRCS = $(shell find ${SRC_DIR} -name *.S -or -name *.c)
OBJS = $(patsubst %.S, %.o, $(patsubst %.c, %.o, $(SRCS)))
OBJS := $(patsubst ${SRC_DIR}/%.o, ${BUILD_DIR}/%.o, ${OBJS})

# 链接目标文件
${TARGET}: ${OBJS} ${LDFILE}
	${CC} ${CFLAGS} ${LDFLAGS} -T ${LDFILE} -o $@ ${OBJS}

# 编译源文件
${BUILD_DIR}/%.o: ${SRC_DIR}/%.S
	${CC} ${CDEFS} ${CFLAGS} -c -o $@ $<
${BUILD_DIR}/%.o: ${SRC_DIR}/%.c
	${CC} ${CDEFS} ${CFLAGS} -c -o $@ $<

run: ${TARGET}
	@echo "Press Ctrl-a and then x to exit QEMU"
	@echo "------------------------------------"
	@${QEMU} ${QFLAGS} -kernel ${TARGET}

debug: ${TARGET}
	@echo "Press Ctrl-C and then Ctrl-D exit GDB and QEMU"
	@echo "-------------------------------------------------------"
	@${QEMU} ${QFLAGS} -kernel ${TARGET} -s -S &
	@${GDB} ${TARGET} -q -x ./init.gdb

code: ${TARGET}
	@${OBJDUMP} -S ${TARGET} | less

clean:
	rm -rf ${BUILD_DIR}/*

.PHONY: clean run debug code
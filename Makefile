CC = D:\i686-elf-tools-windows\bin\i686-elf-gcc.exe
CFLAGS = -ffreestanding -fno-pie -m32 -c 
LDFLAGS = -nostdlib

KERNEL_SRC = src/main.c
KERNEL_OBJ = $(KERNEL_SRC:.c=.o)
BOOTLOADER = bin/bootloader.bin
KERNEL_BIN = bin/kernel.bin

all: $(BOOTLOADER) $(KERNEL_BIN)

$(KERNEL_OBJ): %.o: %.c
	$(CC) $(CFLAGS) -I./include -I./src $< -o $@

$(KERNEL_BIN): $(KERNEL_OBJ)
	i686-elf-ld $(LDFLAGS) -o $@ $^

$(BOOTLOADER): src/boot.asm
	fasm $< $@

test: all
	qemu-system-i386 -drive file=$(BOOTLOADER),format=raw

clean:
	rm -f $(KERNEL_OBJ) $(BOOTLOADER) $(KERNEL_BIN)

.PHONY: all test clean
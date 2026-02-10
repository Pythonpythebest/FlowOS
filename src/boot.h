#include "vga.h"
#include "port_IO.h"
#include "../include/int.h"
#include "kernel/kernel.h"
#include "../include/def.h"
#include "../include/mem.h"
#include "../drivers/keyboard/keyboard.h"



#define cpu_relax()	asm volatile("pause")
#define DELAY_PORT 0x80
#define IO_DELAY() outb(0, DELAY_PORT)

void Boot(void)
{
    vga_init();
    vga_clear();
    vga_set_color(VGA_WHITE, VGA_BLACK);
    vga_println("=== FlowOS Boot ===");

    /* Initialize heap */
    vga_set_color(VGA_CYAN, VGA_BLACK);
    vga_println("Initializing heap...");
    heap_init();
    vga_set_color(VGA_GREEN, VGA_BLACK);
    vga_println("[OK] Heap initialized");

    /* Initialize kernel */
    vga_set_color(VGA_CYAN, VGA_BLACK);
    vga_println("Initializing kernel...");
    kernel_init();
    vga_set_color(VGA_GREEN, VGA_BLACK);
    vga_println("[OK] Kernel initialized");

    /* Initialize interrupts */
    vga_set_color(VGA_CYAN, VGA_BLACK);
    vga_println("Initializing interrupts...");
    interrupts_init();
    vga_set_color(VGA_GREEN, VGA_BLACK);
    vga_println("[OK] Interrupts initialized");

    /* Print system info */
    vga_set_color(VGA_YELLOW, VGA_BLACK);
    vga_println("");
    vga_puts("Kernel version: ");
    vga_println(KERNEL_VERSION);
    vga_puts("Heap size: ");
    vga_putint(heap_get_free() / 1024);
    vga_println(" kB free");

    vga_set_color(VGA_GREEN, VGA_BLACK);
    vga_println("=== Boot Complete ===");
    vga_set_color(VGA_WHITE, VGA_BLACK);

    vga_change_video_mode(VGA_MODE_640x200_16COLOR);
}
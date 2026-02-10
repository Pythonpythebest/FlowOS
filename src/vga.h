#ifndef BOOT_H
#define BOOT_H

#include "../include/int.h"

/* VGA Constants */
#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

/* VGA Color Codes */
#define VGA_BLACK 0
#define VGA_BLUE 1
#define VGA_GREEN 2
#define VGA_CYAN 3
#define VGA_RED 4
#define VGA_MAGENTA 5
#define VGA_BROWN 6
#define VGA_LIGHT_GRAY 7
#define VGA_DARK_GRAY 8
#define VGA_LIGHT_BLUE 9
#define VGA_LIGHT_GREEN 10
#define VGA_LIGHT_CYAN 11
#define VGA_LIGHT_RED 12
#define VGA_LIGHT_MAGENTA 13
#define VGA_YELLOW 14
#define VGA_WHITE 15

/* VGA Video Modes */
#define VGA_MODE_40x25_BW 0x00
#define VGA_MODE_40x25_COLOR 0x01
#define VGA_MODE_80x25_BW 0x02
#define VGA_MODE_80x25_COLOR 0x03
#define VGA_MODE_320x200_4COLOR 0x04
#define VGA_MODE_320x200_2COLOR 0x05
#define VGA_MODE_640x200_2COLOR 0x06
#define VGA_MODE_320x200_16COLOR 0x0D
#define VGA_MODE_640x200_16COLOR 0x0E
#define VGA_MODE_640x350_2COLOR 0x0F
#define VGA_MODE_640x350_16COLOR 0x10
#define VGA_MODE_640x480_2COLOR 0x11
#define VGA_MODE_640x480_16COLOR 0x12
#define VGA_MODE_320x200_256COLOR 0x13

/* Global VGA state */
static uint16_t cursor_x = 0;
static uint16_t cursor_y = 0;
static uint8_t current_color = (VGA_WHITE << 4) | VGA_BLACK;

/* Forward declaration */
static void vga_clear(void);

/* Initialize VGA */
static void vga_init(void)
{
    cursor_x = 0;
    cursor_y = 0;
    current_color = (VGA_WHITE << 4) | VGA_BLACK;
    vga_clear();
}

/* Clear screen */
static void vga_clear(void)
{
    uint16_t *vga = (uint16_t *)VGA_MEMORY;
    uint16_t blank = (current_color << 8) | ' ';
    
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga[i] = blank;
    }
    
    cursor_x = 0;
    cursor_y = 0;
}

/* Set foreground and background color */
static void vga_set_color(uint8_t fg, uint8_t bg)
{
    current_color = (bg << 4) | fg;
}

/* Print a single character */
static void vga_putchar(char c)
{
    uint16_t *vga = (uint16_t *)VGA_MEMORY;
    
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\r') {
        cursor_x = 0;
    } else if (c == '\t') {
        cursor_x += 4;
    } else {
        vga[cursor_y * VGA_WIDTH + cursor_x] = (current_color << 8) | c;
        cursor_x++;
    }
    
    /* Handle line wrapping */
    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }
    
    /* Scroll if needed */
    if (cursor_y >= VGA_HEIGHT) {
        /* Shift lines up */
        for (int i = 0; i < VGA_WIDTH * (VGA_HEIGHT - 1); i++) {
            vga[i] = vga[i + VGA_WIDTH];
        }
        
        /* Clear last line */
        uint16_t blank = (current_color << 8) | ' ';
        for (int i = VGA_WIDTH * (VGA_HEIGHT - 1); i < VGA_WIDTH * VGA_HEIGHT; i++) {
            vga[i] = blank;
        }
        
        cursor_y = VGA_HEIGHT - 1;
    }
}

/* Print a string */
static void vga_puts(const char *str)
{
    while (*str) {
        vga_putchar(*str);
        str++;
    }
}

/* Print a string with newline */
static void vga_println(const char *str)
{
    vga_puts(str);
    vga_putchar('\n');
}

/* Print hex value */
static void vga_puthex(uint32_t val)
{
    const char *hex = "0123456789ABCDEF";
    vga_puts("0x");
    for (int i = 28; i >= 0; i -= 4) {
        vga_putchar(hex[(val >> i) & 0xF]);
    }
}

/* Print integer */
static void vga_putint(int32_t val)
{
    if (val < 0) {
        vga_putchar('-');
        val = -val;
    }
    
    if (val == 0) {
        vga_putchar('0');
        return;
    }
    
    char buffer[12];
    int pos = 0;
    while (val > 0) {
        buffer[pos++] = '0' + (val % 10);
        val /= 10;
    }
    
    while (pos > 0) {
        vga_putchar(buffer[--pos]);
    }
}

/* Change video mode
   mode: 0x00-0x03 = text modes, 0x13 = 320x200 graphics
*/
static void vga_change_video_mode(uint8_t mode)
{
    if (mode == 0x13) {
        vga_println("Graphics mode (320x200) requires bootloader support");
    } else {
        cursor_x = 0;
        cursor_y = 0;
        vga_clear();
    }
}

/* Move cursor to position */
static void vga_set_cursor(uint16_t x, uint16_t y)
{
    if (x < VGA_WIDTH && y < VGA_HEIGHT) {
        cursor_x = x;
        cursor_y = y;
    }
}

/* Get current cursor X */
static uint16_t vga_get_cursor_x(void)
{
    return cursor_x;
}

/* Get current cursor Y */
static uint16_t vga_get_cursor_y(void)
{
    return cursor_y;
}

#endif
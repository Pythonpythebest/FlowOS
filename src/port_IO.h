#ifndef PORTS_H
#define PORTS_H

#include "../include/int.h"

/* Read byte from port */
static inline uint8_t inb(uint16_t port)
{
    uint8_t value;
    asm volatile("inb %1, %0" : "=a" (value) : "Nd" (port));
    return value;
}

/* Write byte to port */
static inline void outb(uint16_t port, uint8_t value)
{
    asm volatile("outb %0, %1" : : "a" (value), "Nd" (port));
}

/* Read word from port */
static inline uint16_t inw(uint16_t port)
{
    uint16_t value;
    asm volatile("inw %1, %0" : "=a" (value) : "Nd" (port));
    return value;
}

/* Write word to port */
static inline void outw(uint16_t port, uint16_t value)
{
    asm volatile("outw %0, %1" : : "a" (value), "Nd" (port));
}

/* Read double word from port */
static inline uint32_t inl(uint16_t port)
{
    uint32_t value;
    asm volatile("inl %1, %0" : "=a" (value) : "Nd" (port));
    return value;
}

/* Write double word to port */
static inline void outl(uint16_t port, uint32_t value)
{
    asm volatile("outl %0, %1" : : "a" (value), "Nd" (port));
}

/* Read quad word from port */
static inline uint64_t inq(uint16_t port)
{
    uint64_t value;
    asm volatile("inq %1, %0" : "=a" (value) : "Nd" (port));
    return value;
}

/* Write quad word to port */
static inline void outq(uint16_t port, uint64_t value)
{
    asm volatile("outq %0, %1" : : "a" (value), "Nd" (port));
}

/* Read string of bytes from port */
static inline void insb(uint16_t port, uint8_t *buffer, uint32_t count)
{
    asm volatile("rep insb" : "+D" (buffer), "+c" (count) : "d" (port) : "memory");
}

/* Write string of bytes to port */
static inline void outsb(uint16_t port, const uint8_t *buffer, uint32_t count)
{
    asm volatile("rep outsb" : "+S" (buffer), "+c" (count) : "d" (port));
}

/* Read string of words from port */
static inline void insw(uint16_t port, uint16_t *buffer, uint32_t count)
{
    asm volatile("rep insw" : "+D" (buffer), "+c" (count) : "d" (port) : "memory");
}

/* Write string of words to port */
static inline void outsw(uint16_t port, const uint16_t *buffer, uint32_t count)
{
    asm volatile("rep outsw" : "+S" (buffer), "+c" (count) : "d" (port));
}

/* Read string of double words from port */
static inline void insl(uint16_t port, uint32_t *buffer, uint32_t count)
{
    asm volatile("rep insl" : "+D" (buffer), "+c" (count) : "d" (port) : "memory");
}

/* Write string of double words to port */
static inline void outsl(uint16_t port, const uint32_t *buffer, uint32_t count)
{
    asm volatile("rep outsl" : "+S" (buffer), "+c" (count) : "d" (port));
}

#endif
#ifndef KERNEL_H
#define KERNEL_H

#include "vga.h"
#include "port_IO.h"
#include "../../include/int.h"
#include "../../include/def.h"
#include "../boot.h"

/* Kernel version */
#define KERNEL_VERSION "1.0"

/* CPU Control */

static inline void cpu_enable_interrupts(void)
{
    asm volatile("sti");
}

static inline void cpu_disable_interrupts(void)
{
    asm volatile("cli");
}

static inline void cpu_nop(void)
{
    asm volatile("nop");
}

static inline void cpu_pause(void)
{
    asm volatile("pause");
}

/* Memory barriers */
static inline void cpu_memory_fence(void)
{
    asm volatile("mfence" : : : "memory");
}

static inline void cpu_read_fence(void)
{
    asm volatile("lfence" : : : "memory");
}

static inline void cpu_write_fence(void)
{
    asm volatile("sfence" : : : "memory");
}

/* Read CPU flags */
static inline uint64_t cpu_read_flags(void)
{
    uint64_t flags;
    asm volatile("pushfq; popq %0" : "=r" (flags));
    return flags;
}

/* Write CPU flags */
static inline void cpu_write_flags(uint64_t flags)
{
    asm volatile("pushq %0; popfq" : : "r" (flags));
}

/* Read CR0 (control register 0) */
static inline uint64_t cpu_read_cr0(void)
{
    uint64_t cr0;
    asm volatile("movq %%cr0, %0" : "=r" (cr0));
    return cr0;
}

/* Write CR0 */
static inline void cpu_write_cr0(uint64_t cr0)
{
    asm volatile("movq %0, %%cr0" : : "r" (cr0));
}

/* Read CR3 (page directory base) */
static inline uint64_t cpu_read_cr3(void)
{
    uint64_t cr3;
    asm volatile("movq %%cr3, %0" : "=r" (cr3));
    return cr3;
}

/* Write CR3 */
static inline void cpu_write_cr3(uint64_t cr3)
{
    asm volatile("movq %0, %%cr3" : : "r" (cr3));
}

/* Read CR4 */
static inline uint64_t cpu_read_cr4(void)
{
    uint64_t cr4;
    asm volatile("movq %%cr4, %0" : "=r" (cr4));
    return cr4;
}

/* Write CR4 */
static inline void cpu_write_cr4(uint64_t cr4)
{
    asm volatile("movq %0, %%cr4" : : "r" (cr4));
}

/* Read MSR (Model Specific Register) */
static inline uint64_t cpu_read_msr(uint32_t msr)
{
    uint32_t low, high;
    asm volatile("rdmsr" : "=a" (low), "=d" (high) : "c" (msr));
    return ((uint64_t)high << 32) | low;
}

/* Write MSR */
static inline void cpu_write_msr(uint32_t msr, uint64_t value)
{
    uint32_t low = value & 0xFFFFFFFF;
    uint32_t high = value >> 32;
    asm volatile("wrmsr" : : "a" (low), "d" (high), "c" (msr));
}

/* Get current CPU id */
static inline uint32_t cpu_get_id(void)
{
    uint32_t id;
    asm volatile("movl %%ebx, %0; cpuid; movl %%ebx, %1" : "=r" (id) : "0" (1) : "ebx");
    return id;
}

enum task_state{
    ready = 0,
    running = 1,
    blocked = 2,
    terminated = 3
};

/* Task/Process structures */
typedef struct {
    uint32_t id;
    void *stack;
    void *entry;
    uint32_t priority;
    enum task_state state;  /* 0=ready, 1=running, 2=blocked, 3=terminated */
} task_t;

/* Interrupt handler type */
typedef void (*interrupt_handler_t)(uint32_t irq);

/* Global kernel state */
static uint64_t kernel_ticks = 0;
static uint32_t task_counter = 0;
static interrupt_handler_t interrupt_handlers[256] = {NULL};

/* Kernel initialization */
static void kernel_init(void)
{
    kernel_ticks = 0;
    task_counter = 0;
    
    /* Clear interrupt handlers */
    for (int i = 0; i < 256; i++) {
        interrupt_handlers[i] = NULL;
    }
}

/* Kernel panic - stop execution */
static void kernel_panic(const char *msg)
{
    cpu_disable_interrupts();
    
    /* TODO: Print error message using vga_println */
    
    while (1) {
        vga_println(msg);
        CPU_HALT();
    }
}

/* Get system ticks */
static inline uint64_t kernel_get_ticks(void)
{
    return kernel_ticks;
}

/* Increment ticks (called by timer interrupt) */
static inline void kernel_tick(void)
{
    kernel_ticks++;
}

/* Register interrupt handler */
static inline void kernel_register_interrupt(uint32_t irq, interrupt_handler_t handler)
{
    if (irq < 256) {
        interrupt_handlers[irq] = handler;
    }
}

/* Get interrupt handler */
static inline interrupt_handler_t kernel_get_interrupt_handler(uint32_t irq)
{
    if (irq < 256) {
        return interrupt_handlers[irq];
    }
    return NULL;
}

/* Handle interrupt */
static inline void kernel_handle_interrupt(uint32_t irq)
{
    interrupt_handler_t handler = kernel_get_interrupt_handler(irq);
    if (handler) {
        handler(irq);
    }
}

int TaskAmount;
/* Create new task */
static task_t *kernel_create_task(void (*entry)(void), uint32_t priority)
{
    task_t *task = (task_t *)malloc(sizeof(task_t));
    if (!task) return NULL;
    
    task->id = task_counter++;
    task->entry = entry;
    task->priority = priority;
    task->state = ready;
    task->stack = malloc(4096);  /* 4KB stack */
    TaskAmount += 1;
    
    return task;
}

/* Kernel main - entry point */
static void kernel_main(void)
{
    Boot();
    kernel_init();
}

#endif
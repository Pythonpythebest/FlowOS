#ifndef MEM_H
#define MEM_H

#include <../include/int.h>
#include <../include/def.h>

/* Heap configuration */
#define HEAP_START 0x100000
#define HEAP_MAX_SIZE 0x1000000  /* 16MB */

/* Memory block header */
typedef struct {
    size_t size;
    int free;
    struct block *next;
} block_t;

/* Global heap state */
static block_t *heap_head = NULL;
static uint8_t *heap_ptr = (uint8_t *)HEAP_START;
static size_t heap_used = 0;

/* Initialize heap */
static void heap_init(void)
{
    heap_head = NULL;
    heap_ptr = (uint8_t *)HEAP_START;
    heap_used = 0;
}

/* Allocate memory from heap */
static void *malloc(size_t size)
{
    if (size == 0) return NULL;
    
    /* Find free block */
    block_t *block = heap_head;
    while (block) {
        if (block->free && block->size >= size) {
            block->free = 0;
            return (void *)(block + 1);
        }
        block = block->next;
    }
    
    /* No free block, allocate new one */
    if (heap_used + size + sizeof(block_t) > HEAP_MAX_SIZE) {
        return NULL;  /* Out of heap space */
    }
    
    block_t *new_block = (block_t *)heap_ptr;
    new_block->size = size;
    new_block->free = 0;
    new_block->next = heap_head;
    heap_head = new_block;
    
    heap_ptr += size + sizeof(block_t);
    heap_used += size + sizeof(block_t);
    
    return (void *)(new_block + 1);
}

/* Free allocated memory */
static void free(void *ptr)
{
    if (!ptr) return;
    
    block_t *block = (block_t *)ptr - 1;
    block->free = 1;
}

/* Reallocate memory */
static void *realloc(void *ptr, size_t size)
{
    if (!ptr) return malloc(size);
    if (size == 0) {
        free(ptr);
        return NULL;
    }
    
    block_t *block = (block_t *)ptr - 1;
    
    if (block->size >= size) {
        return ptr;  /* Block is large enough */
    }
    
    /* Need bigger block */
    void *new_ptr = malloc(size);
    if (!new_ptr) return NULL;
    
    /* Copy old data */
    for (size_t i = 0; i < block->size; i++) {
        ((uint8_t *)new_ptr)[i] = ((uint8_t *)ptr)[i];
    }
    
    free(ptr);
    return new_ptr;
}

/* Allocate and zero memory */
static void *calloc(size_t count, size_t size)
{
    size_t total = count * size;
    void *ptr = malloc(total);
    
    if (ptr) {
        uint8_t *p = (uint8_t *)ptr;
        for (size_t i = 0; i < total; i++) {
            p[i] = 0;
        }
    }
    
    return ptr;
}

/* Get heap usage stats */
static size_t heap_get_used(void)
{
    return heap_used;
}

/* Get available heap space */
static size_t heap_get_free(void)
{
    return HEAP_MAX_SIZE - heap_used;
}

#endif
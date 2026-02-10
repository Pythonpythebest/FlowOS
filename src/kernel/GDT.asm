; =====================================================
; GDT.asm — Enter Protected Mode and jump to C kernel
; FASM
; =====================================================

use16

; -----------------------------
; GDT STRUCTURE
; -----------------------------
gdt_start:
    dq 0x0000000000000000      ; NULL

gdt_code:
    dq 0x00CF9A000000FFFF      ; 0x08 - code segment

gdt_data:
    dq 0x00CF92000000FFFF      ; 0x10 - data segment

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

CODE_SEL equ 0x08
DATA_SEL equ 0x10

; -----------------------------
; ENTER PROTECTED MODE
; -----------------------------
start:
    cli
    lgdt [gdt_descriptor]

    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp CODE_SEL:protected_mode_entry


; =====================================================
; 32-BIT MODE
; =====================================================
use32
protected_mode_entry:

    ; load data segments
    mov ax, DATA_SEL
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    ; setup 32-bit stack (top at 90000h)
    mov esp, 0x90000

    ; -----------------------------
    ; jump to kernel (1MB)
    ; -----------------------------
    mov eax, 0x00100000
    call eax

.hang:
    cli
    hlt
    jmp .hang

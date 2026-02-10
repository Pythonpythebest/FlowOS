; =====================================================
; boot.asm — Stage 1 Bootloader (512 bytes)
; Loads GDT.asm at 0x8000
; =====================================================

org 0x7C00
use16

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00
    sti

    ; -----------------------------
    ; Load GDT.asm (stage 2)
    ; -----------------------------
    mov ah, 0x02        ; BIOS read sectors
    mov al, 1           ; 1 sector
    mov ch, 0           ; cylinder 0
    mov cl, 2           ; sector 2
    mov dh, 0           ; head 0
    mov dl, dl ; BIOS sets DL
    mov bx, 0x8000      ; load address
    int 0x13

    jc disk_error        ; jump if read fails

    ; Jump to loaded code
    jmp 0x0000:0x8000

disk_error:
    cli
    hlt
    jmp $

times 510 - ($ - $$) db 0
dw 0xAA55

section .data

gdtr:
    dw 0
    dq 0

section .text
bits 64

; rdi = &gdtr
global load_gdt
load_gdt:
    cli
    lgdt [rdi]

    push qword 0x08
    lea rax, [rel .reload]
    push rax
    o64 retf
    .reload:
        mov ax, 0x10
        mov ds, ax
        mov es, ax
        mov fs, ax
        mov gs, ax
        mov ss, ax
        ret

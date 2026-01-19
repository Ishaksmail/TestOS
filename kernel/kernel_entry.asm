global _start
extern kernel_main

section .text
_start:
    cli                 ; إيقاف المقاطعات
    mov esp, stack_top  ; إعداد الـ stack
    call kernel_main

.hang:
    hlt
    jmp .hang

section .bss
align 16
stack_bottom:
    resb 16384          ; 16 KB stack
stack_top:

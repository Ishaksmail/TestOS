bits 16
org 0x7C00

start:
    mov ax, 0x07C0
    mov ds, ax
    
    mov si, msg
    call print_string
    jmp $

print_string:
    mov ah, 0x0E
.loop:
    lodsb
    cmp al, 0
    je .done
    int 0x10
    jmp .loop
.done:
    ret

msg db "TestOS Bootloader Starting...", 0

times 510-($-$$) db 0
dw 0xAA55

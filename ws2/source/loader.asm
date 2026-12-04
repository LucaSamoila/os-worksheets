global loader
extern sum_of_three
extern product_of_two
extern max_of_two

MAGIC_NUMBER      equ 0x1BADB002
FLAGS             equ 0x0
CHECKSUM          equ -MAGIC_NUMBER
KERNEL_STACK_SIZE equ 4096

section .text
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

loader:
    mov esp, kernel_stack + KERNEL_STACK_SIZE

    push dword 30
    push dword 20
    push dword 10
    call sum_of_three
    add esp, 12

    push dword 7
    push dword 6
    call product_of_two
    add esp, 8

    push dword 99
    push dword 17
    call max_of_two
    add esp, 8

.loop:
    jmp .loop

section .bss
align 4
kernel_stack:
    resb KERNEL_STACK_SIZE

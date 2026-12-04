%include "asm_io.inc"

segment .data
msg     db "Sum of 1..100 = ", 0

segment .bss
array   resd 100

segment .text
        global asm_main
asm_main:
        enter 0,0
        pusha

        mov ecx, 100
        mov ebx, array
        mov edx, 1
fill_loop:
        mov [ebx], edx
        add ebx, 4
        inc edx
        loop fill_loop

        mov eax, 0
        mov ebx, array
        mov ecx, 100
sum_loop:
        add eax, [ebx]
        add ebx, 4
        loop sum_loop

        mov ebx, eax
        mov eax, msg
        call print_string
        mov eax, ebx
        call print_int
        call print_nl

        popa
        mov eax, 0
        leave
        ret
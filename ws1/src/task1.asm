%include "asm_io.inc"

segment .data
num1    dd 5
num2    dd 7
msg     db "num1 + num2 = ", 0

segment .text
        global asm_main
asm_main:
        enter 0,0
        pusha

        mov eax, msg
        call print_string

        mov eax, [num1]
        add eax, [num2]
        call print_int
        call print_nl

        popa
        mov eax, 0
        leave
        ret
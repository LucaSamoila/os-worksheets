%include "asm_io.inc"

segment .data
name_prompt  db "Enter your name: ", 0
count_prompt db "How many times should I welcome you (51-99)? ", 0
err_small    db "Error: the number must be greater than 50.", 10, 0
err_large    db "Error: the number must be less than 100.", 10, 0
hello        db "Welcome, ", 0
excl         db "!", 0
scan_fmt     db "%63s", 0

segment .bss
user_name resb 64

segment .text
        extern scanf
        global asm_main
asm_main:
        enter 0,0
        pusha

        mov eax, name_prompt
        call print_string

        push dword user_name
        push dword scan_fmt
        call scanf
        add esp, 8

        mov eax, count_prompt
        call print_string
        call read_int
        mov ebx, eax

        cmp ebx, 50
        jle too_small
        cmp ebx, 100
        jge too_large

print_loop:
        mov eax, hello
        call print_string
        mov eax, user_name
        call print_string
        mov eax, excl
        call print_string
        call print_nl
        dec ebx
        jnz print_loop
        jmp done

too_small:
        mov eax, err_small
        call print_string
        jmp done

too_large:
        mov eax, err_large
        call print_string

done:
        popa
        mov eax, 0
        leave
        ret
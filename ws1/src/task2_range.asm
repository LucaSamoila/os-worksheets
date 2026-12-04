%include "asm_io.inc"

segment .data
msg_lo  db "Enter start of range (1-100): ", 0
msg_hi  db "Enter end of range (1-100): ", 0
msg_err db "Error: need 1 <= start <= end <= 100.", 10, 0
msg_sum db "Sum of range = ", 0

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

        mov eax, msg_lo
        call print_string
        call read_int
        mov esi, eax

        mov eax, msg_hi
        call print_string
        call read_int
        mov edi, eax

        cmp esi, 1
        jl bad_range
        cmp edi, 100
        jg bad_range
        cmp esi, edi
        jg bad_range

        mov ecx, edi
        sub ecx, esi
        inc ecx

        mov ebx, esi
        dec ebx
        shl ebx, 2
        add ebx, array

        mov eax, 0
range_loop:
        add eax, [ebx]
        add ebx, 4
        loop range_loop

        mov ebx, eax
        mov eax, msg_sum
        call print_string
        mov eax, ebx
        call print_int
        call print_nl
        jmp done

bad_range:
        mov eax, msg_err
        call print_string

done:
        popa
        mov eax, 0
        leave
        ret
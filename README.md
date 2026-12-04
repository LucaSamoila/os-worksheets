# Luca Samoila [25061003] - Worksheets 0, 1 & 2 (Parts 1 & 2)

## Worksheet 0

This worksheet was about getting comfortable with C pointers again and with compiling and committing from the server, so I will not go into as much detail as I did for Worksheets 1 & 2. I wrote each task as its own `.c` file in `ws0` and compiled them with `clang -Wall -Wextra`. The screenshot shows all six running.

- **`ptr_basic.c`:** a pointer to `n`, used to add one to it (`n = 6`).
- **`array_ptr.c`:** loops over `{10, 30, 2000}` with a pointer, printing each value and its address. The addresses are 4 bytes apart because `p++` moves by the size of an `int`.
- **`compare.c`:** `same()` checks two arrays match for `length` elements, and returns 0 if either pointer is `NULL`.
- **`sum_file.c`:** reads the numbers from `foo.txt` with `fscanf` and prints their sum, 154.
- **`swap.c`:** swaps any two values byte by byte. I added a size parameter, because a `void *` can't tell the function how many bytes to swap.
- **`print_array.c`:** prints a 2D array from a flat pointer, using `arr[row * width + col]`.

<img width="560" height="402" alt="image" src="https://github.com/user-attachments/assets/4b4fee95-0484-4473-8982-1a7644a2ae2c" />

### Task 2: TicTacToe

The game is split across three files in `ws0/tictactoe`: `board.h` (the `Board` struct and function declarations, with include guards), `board.c` (the board logic) and `main.c` (the game loop). Every function in `board.c` takes a `Board *`, which is where the pointers come in. The board is passed by address so the functions change the real board instead of a copy, and the ones that only read it take a `const Board *`.

`board_winner` checks the eight winning lines (three rows, three columns, two diagonals) against a table of cell indexes, and `main.c` reads each move with `fgets` and `sscanf` so that typing something invalid just asks again. The screenshot shows a game where X took the diagonal (squares 1, 5 and 9) and the program announced the winner.

<img width="1099" height="934" alt="image" src="https://github.com/user-attachments/assets/21643fc8-6651-4cb6-9e19-77f9da0f44ba" />

## Worksheet 1

In this worksheet I wrote small assembler programs (NASM, 32-bit) and ran them from a C program. Everything is in `ws1/src`, with the `Makefile` in `ws1`. The files `asm_io.asm` and `asm_io.inc` come from Blackboard and give me routines such as `print_int`, `print_string`, `print_nl` and `read_int`, so I don't have to write my own input and output.

### Task 1

Each program only contains a function called `asm_main`. The program's real entry point is `main` in `driver.c`, which just calls `asm_main` and returns whatever it returns. This is how I link C and assembler together, and I compile and link the pieces like this:

```
nasm -f elf task1.asm -o task1.o
nasm -f elf asm_io.asm -o asm_io.o
gcc -m32 -c driver.c -o driver.o
gcc -m32 driver.o task1.o asm_io.o -o task1
```

`-f elf` makes a 32-bit object file, and `-m32` tells gcc to build 32-bit code, because the server itself is 64-bit.

**`task1.asm`** adds two integers stored in global memory and prints the result. The two numbers are in the `.data` section, which is for variables that have a starting value:

```nasm
segment .data
num1    dd 5
num2    dd 7
msg     db "num1 + num2 = ", 0
```

`dd` reserves a 4-byte (double word) value, and `db` reserves bytes for a string. The `0` at the end of the string is the terminator that `print_string` looks for. The program itself:

```nasm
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
```

`enter 0,0` sets up a stack frame for the function and `leave` removes it again, and `pusha` and `popa` save and restore all the general-purpose registers so I don't disturb the C code that called me. The important detail is the difference between `msg` and `[num1]`. `mov eax, msg` puts the address of the string in `eax`, which is what `print_string` expects, while `mov eax, [num1]` loads the value stored at that address, because the square brackets mean "the contents of memory here". I then add `num2` straight from memory into `eax`, and `print_int` prints whatever is in `eax`. Finally, `mov eax, 0` sets the return value, so `main` returns 0 to the operating system.

**`task1_2.asm`** is the program from slide 22 of the lecture. It asks for two numbers, adds them and prints a sentence. The strings are in `.data`, but the three integers are in the `.bss` section, which only reserves space and doesn't give it a starting value:

```nasm
segment .bss
integer1 resd 1
integer2 resd 1
result   resd 1
```

`resd 1` reserves one double word. Reading a number is a call to `read_int`, which returns what the user typed in `eax`, and then I store it in memory:

```nasm
        mov eax, msg1
        call print_string
        call read_int
        mov [integer1], eax
```

I do that twice (once for each number), then add them and keep the answer in memory:

```nasm
        mov eax, [integer1]
        add eax, [integer2]
        mov [result], eax
```

The sentence is printed in pieces: a string (loaded as an address), then a number (loaded as a value), then the next string, and so on, which gives `The sum of 20 and 22 is: 42`. This version has no `enter` and `leave`. It doesn't need them, because it uses no local variables on the stack, and `pusha`, `popa` and `ret` are enough.

The screenshot shows both programs running. `task1` prints `num1 + num2 = 12` (5 + 7), and for `task1_2` I entered 20 and 22 and got 42.

<img width="664" height="117" alt="image" src="https://github.com/user-attachments/assets/aeba5bc5-18e2-4dfc-9520-1c51fc003ff1" />

### Task 2

**`task2_welcome.asm`** asks for a name and a number, checks the number is greater than 50 and less than 100, and then prints a welcome message that many times (so 51 to 99 are accepted). It prints an error if the number is out of range.

For the name I needed a string, and `asm_io` has no routine for reading one. So I called the C library function `scanf` from my assembler code, which is the "call C from assembler" idea from the worksheet. I follow the cdecl convention: push the arguments right to left, call the function, then add to `esp` to remove the arguments again. `scanf` is declared with `extern`, and the name is read into a 64-byte buffer reserved in `.bss`:

```nasm
        push dword user_name
        push dword scan_fmt
        call scanf
        add esp, 8
```

`scan_fmt` is the string `"%63s"`, which reads at most 63 characters, so the 64-byte buffer can't overflow. I read the number with `read_int` and keep it in `ebx`, then do the range check with `cmp` and conditional jumps:

```nasm
        cmp ebx, 50
        jle too_small
        cmp ebx, 100
        jge too_large
```

`jle` jumps if the number is less than or equal to 50, and `jge` if it's greater than or equal to 100, and each jumps to a label that prints the matching error. If neither jump is taken, the number is valid and the program falls into the loop. The loop is the assembler version of a `while` loop. Each time round it prints `Welcome, `, the name and `!`, and then `dec ebx` subtracts one from the counter, and `jnz print_loop` jumps back if the counter isn't zero yet:

```nasm
print_loop:
        ...
        dec ebx
        jnz print_loop
```

**A limitation I found:** the name has to be a single word. `%s` in `scanf` stops reading at the first space. In the first run in the screenshot I typed my name `Luca Samoila`, so `scanf` took only `Luca` and left ` Samoila` waiting in the input. The next call, `read_int`, tried to read a number from the text `Samoila`, which failed, so the value it handed back wasn't a real number. It happened to be big enough to trigger the "must be less than 100" error, and the program ended without ever waiting for me. The `52` I typed after that went to the shell instead, which is why it says `52: command not found`. For the second run I typed `LucaSamoila` as a single word and `52`, and it printed the welcome message 52 times, which is the correct result. The worksheet only asks for a name, so I left it at one word, but to support spaces I'd have to read a whole line character by character with `read_char`.

<img width="774" height="1141" alt="image" src="https://github.com/user-attachments/assets/98f61953-4855-4427-8e4d-5db02cf605b6" />

**`task2_sum.asm`** defines an array of 100 elements, fills it with the numbers 1 to 100, and then adds them up. The array goes in `.bss`, since it starts empty and the program fills it in:

```nasm
segment .bss
array   resd 100
```

`resd 100` reserves 100 double words, which is 400 bytes, because each integer takes 4 bytes. The first loop fills it. `ebx` holds the address of the element being written, `edx` holds the value to store, and `ecx` is the loop counter:

```nasm
        mov ecx, 100
        mov ebx, array
        mov edx, 1
fill_loop:
        mov [ebx], edx
        add ebx, 4
        inc edx
        loop fill_loop
```

`mov [ebx], edx` writes the value into the array at the address in `ebx`. Then I move `ebx` on by 4 bytes to reach the next element (it's 4 and not 1 because each element is 4 bytes wide) and add one to the value. The `loop` instruction does two jobs in one: it subtracts 1 from `ecx` and jumps back to the label until `ecx` reaches zero, so the body runs exactly 100 times.

The second loop has the same shape, but it reads instead of writes. `eax` starts at 0 and acts as the running total, and each time round it adds the current element and moves to the next one:

```nasm
        mov eax, 0
        mov ebx, array
        mov ecx, 100
sum_loop:
        add eax, [ebx]
        add ebx, 4
        loop sum_loop
```

Before printing, I copy the total into `ebx`, because `eax` is needed to hold the address of the label string for `print_string`, and then I move it back into `eax` for `print_int`. The result is `5050`, which is what the formula n(n+1)/2 gives for n = 100, so I know it's correct.

<img width="688" height="43" alt="image" src="https://github.com/user-attachments/assets/8628ee28-58d6-4968-80fb-e638f9fc842b" />

**`task2_range.asm`** extends the previous program. It fills the same 100-element array with 1 to 100, but then asks the user for the start and end of a range, checks that the range is valid, and prints the sum of just that part of the array.

I read the two numbers with `read_int` and keep them in `esi` (start) and `edi` (end), which keeps `eax`, `ebx` and `ecx` free for the loops. The range is valid only if it satisfies 1 <= start <= end <= 100, so I check it with three compare-and-jump pairs, and if any fails the program jumps to an error message:

```nasm
        cmp esi, 1
        jl bad_range
        cmp edi, 100
        jg bad_range
        cmp esi, edi
        jg bad_range
```

For a valid range I need to know how many elements to add and where to start. The count is `end - start + 1`, which goes in `ecx` for the `loop` instruction. The array is numbered from 0 but the user counts from 1, so the first element is at index `start - 1`. Since each element is 4 bytes, its address is the array's address plus `(start - 1) * 4`, and shifting left by 2 (`shl ebx, 2`) does the multiplication by 4:

```nasm
        mov ecx, edi
        sub ecx, esi
        inc ecx

        mov ebx, esi
        dec ebx
        shl ebx, 2
        add ebx, array
```

After that the loop is the same as before: add the element at `ebx` to the total in `eax`, move `ebx` on by 4, and repeat until `ecx` reaches zero.

In the first run in the screenshot I entered 1 and 10, which gave 55 (1 + 2 + ... + 10). In the second I entered 10 and 5, where the start is bigger than the end, so the third check caught it and the program printed the error message instead of a sum.

<img width="704" height="157" alt="image" src="https://github.com/user-attachments/assets/53874acc-6638-406f-b712-eefdee84d30f" />

### Task 3: the Makefile

Up to now I was building each program by typing four commands by hand. The Makefile in `ws1` does it for me, and it has a rule for each kind of file, so `make` knows how to get from source to a working program. It starts with some variables, so a flag only has to be changed in one place:

```make
SRC      = src
NASM     = nasm -f elf -I$(SRC)/
CC       = gcc
LDFLAGS  = -m32 -no-pie

PROGRAMS = $(SRC)/task1 $(SRC)/task1_2 \
           $(SRC)/task2_welcome $(SRC)/task2_sum $(SRC)/task2_range
```

The `-I$(SRC)/` flag tells `nasm` to look in `src` for `asm_io.inc`, because the Makefile runs from `ws1`, one level above it. `-no-pie` stops a linker error that happens with 32-bit assembler objects on a modern Ubuntu. The first target is `all`, which depends on every program, so a plain `make` builds all five:

```make
all: $(PROGRAMS)
```

Each program is linked from its own `.o` file plus `driver.o` and `asm_io.o`. I used one pattern rule for all of them, where `%` stands for the program's name, so I don't have to write five almost identical rules. The `$<` is the first prerequisite (the program's own `.o`) and `$@` is the target:

```make
$(PROGRAMS): $(SRC)/%: $(SRC)/%.o $(SRC)/driver.o $(SRC)/asm_io.o
	$(CC) $(LDFLAGS) $(SRC)/driver.o $< $(SRC)/asm_io.o -o $@
```

Two more rules turn an `.asm` file into a `.o` file with `nasm`, and `driver.c` into `driver.o` with `gcc -m32`. The `.asm` rule also lists `asm_io.inc` as a prerequisite, so if that file changes, everything is assembled again. Finally, there's a `clean` rule that deletes the `.o` files and the programs. I marked `all` and `clean` as `.PHONY`, because they're actions and not real files, and I added `.SECONDARY:` so make doesn't delete the `.o` files it treats as intermediate.

The screenshot is `make clean && make` from scratch. The `rm` line is the clean, and then you can see it assembling `task1.asm`, compiling `driver.c` and assembling `asm_io.asm` once, and then linking each program. `driver.o` and `asm_io.o` are built only once and reused by all five programs, which is the main saving. The `.note.GNU-stack` warnings come from the `asm_io.asm` file that came from Blackboard, which doesn't mark its stack as non-executable. They're only warnings, and every program still links and runs correctly.

<img width="952" height="461" alt="image" src="https://github.com/user-attachments/assets/45a1438d-974e-4d21-bda4-ad65dc094e29" />

After the full build, I ran `make` again without changing anything. It says `Nothing to be done for 'all'`. This is the main reason to use a Makefile instead of typing the commands by hand. Make compares the timestamp of each target with the files it depends on, and since none of my `.asm` or `.c` files had changed since the programs were built, it skipped every step. If I edit one source file, only the programs that depend on it are rebuilt, and everything else is left alone.

<img width="586" height="39" alt="image" src="https://github.com/user-attachments/assets/56bab2b1-2abd-4b72-b161-e43dd2ecbc2e" />

To check that it only rebuilds what has changed, I used `touch` to update the timestamp on `task2_sum.asm` without changing its contents, and then ran `make` again. This time it assembled that one file with `nasm` and relinked `task2_sum`. It didn't touch the other four programs, `driver.o` or `asm_io.o`, because nothing they depend on had changed. The `.note.GNU-stack` warning is the same harmless one from `asm_io.o` that appeared in the full build.

<img width="933" height="116" alt="image" src="https://github.com/user-attachments/assets/d53eced7-5aab-476c-a0fc-3da0ade14bd5" />

### Summary of Worksheet 1

All five programs build with a single `make` and give the right results. The main things I learned were how to call an assembler function from C, the difference between an address (`mov eax, msg`) and a value (`mov eax, [num1]`), how to turn loops and `if` checks into compares and jumps, and how to call a C library function (`scanf`) from assembler. The one limitation I know of is that `task2_welcome` only accepts a one-word name.


## Worksheet 2

For this worksheet I built a very small operating system that boots from scratch using GRUB Legacy and runs inside qemu. It writes to the screen through the framebuffer, reads the keyboard using interrupts, and ends up as a tiny shell. Parts 1 and 2 are both in the `ws2` folder, because Part 2 builds directly on Part 1 (same loader, same Makefile and same framebuffer driver), and splitting them would only have meant copying everything twice.

## Part 1

### Task 1: the smallest OS

I started by setting up the directory layout the worksheet asks for. `source` holds the kernel and linker script, `drivers` is for the hardware code I add later, and `iso/boot/grub` holds the files GRUB needs to boot the image. The `Makefile` and `README.md` sit above them. The screenshot below is `find` showing that structure.

<img width="626" height="126" alt="image" src="https://github.com/user-attachments/assets/702bce75-359c-4ff9-9ba7-bb8514476c0f" />

The kernel itself is `loader.asm`. GRUB will only jump into something that has a multiboot header, so the first thing in the file is three 32-bit values: the magic number `0x1BADB002`, the flags (0), and a checksum of `-MAGIC_NUMBER`, so that the three add up to zero.

```nasm
MAGIC_NUMBER equ 0x1BADB002
FLAGS        equ 0x0
CHECKSUM     equ -MAGIC_NUMBER
```

After the header comes the `loader` label. It does `mov eax, 0xCAFEBABE` and then loops forever with `jmp .loop`. There's no C library or stack yet, so there's nothing else it can safely do.

I also wrote a linker script, `link.ld`, which places the kernel at `0x00100000` (1 MB). Everything below that is used by GRUB, the BIOS and memory-mapped I/O. Each section is aligned to 4 KB. `menu.lst` tells GRUB where the kernel is, and I set `timeout=0` so it boots straight away without showing the menu.

The screenshot shows my Makefile building it. `nasm -f elf` assembles the loader into an object file, and `ld -T source/link.ld -melf_i386` links it into `kernel.elf` using my linker script. I added `-z noexecstack` to the linker flags to get rid of a linker warning. The next two `cp` lines copy the kernel and GRUB's `stage2_eltorito` file into the `iso` folder, and `genisoimage` packs the folder into `os.iso`. The `find iso | sort` at the bottom is the check the worksheet asks for, and it shows `menu.lst`, `stage2_eltorito` and `kernel.elf` are all in the right places.

<img width="1122" height="209" alt="image" src="https://github.com/user-attachments/assets/d125da05-853b-4211-8ef9-0fd61383b761" />

This is the result of `make run`. SeaBIOS starts and boots from the CD image, then GRUB 0.95 loads and shows my `os` entry. The `[Multiboot-elf ...]` line at the bottom shows that GRUB found my multiboot header and accepted the kernel. The entry point is `0x10000c`, which is just above the 1 MB mark where my linker script placed the code (the extra 12 bytes are the multiboot header at the start of the `.text` section).

The screen stops here because my OS only writes a value into `eax` and then loops forever. There's nothing else for it to display, so this is as far as the visible output goes.

<img width="632" height="587" alt="image" src="https://github.com/user-attachments/assets/29fc5540-65f5-48f6-ae1e-18aa8630fc85" />

To check that the kernel really ran, I used qemu's `-d cpu` option, which writes the CPU registers to `logQ.txt` while the machine runs. Because my OS loops forever, I let it run for a few seconds and stopped it with Ctrl+C. Then I searched the log for the value I wrote, and `grep` found several lines with `EAX=cafebabe`. That proves my code ran after booting the machine from scratch, with GRUB loading it and jumping to it.

The log fills with repeats of the same line, because the CPU keeps executing the `jmp .loop` instruction. That's why I only show the first three matches with `head -3`.

<img width="815" height="66" alt="image" src="https://github.com/user-attachments/assets/764a511b-eb6e-4be9-924b-62a8110f07b7" />

### Task 2: calling C from assembler

C code needs a stack, because function calls store arguments, return addresses and local variables there, and when the machine boots there isn't one. So I reserved 4096 bytes in the `.bss` section of `loader.asm` and pointed `esp` at the top of that space, since the stack grows downwards.

```nasm
loader:
    mov esp, kernel_stack + KERNEL_STACK_SIZE
```

From there I call my C functions using the cdecl convention. I push the arguments right to left, `call` the function, and then add to `esp` to take the arguments off the stack again. The result comes back in `eax`.

```nasm
    push dword 30
    push dword 20
    push dword 10
    call sum_of_three
    add esp, 12
```

Besides `sum_of_three` from the book, I wrote two more functions in `kmain.c`: `product_of_two` and `max_of_two`. I call each one from the loader in the same way.

The screenshot shows the extended Makefile building everything. `make clean` removes the old files first, `nasm` assembles the loader, and `gcc` compiles `kmain.c`. There's no operating system underneath, so I compile it as a freestanding 32-bit program: `-m32` for 32-bit, `-nostdlib -nostdinc -nostartfiles -nodefaultlibs` so it doesn't pull in the C library, and `-fno-builtin` and `-fno-stack-protector` so gcc doesn't add things that rely on one. I also use `-Wall -Wextra -Werror` so any warning stops the build. I added `-fno-pie` because gcc makes position-independent code by default, which doesn't suit a kernel linked at a fixed address. Then `ld` links the loader and the C object together into `kernel.elf`, and the last few lines build the ISO as before.

<img width="1306" height="130" alt="image" src="https://github.com/user-attachments/assets/e0aad5f6-0a8b-40e1-a638-f1beab625627" />

To check that the C functions returned the right values, I used `grep -o` to pull just the `EAX=` values out of `logQ.txt` in the order they happened, `uniq` to collapse repeated lines, and `tail -4` to look at the end of the run. My first attempt used `head` instead, which showed matches from before my kernel had started, because the GRUB and BIOS code also changes `eax`. Looking at the end of the log was the fix.

The first value, `2badb002`, is the magic number GRUB puts in `eax` when it hands control over to a multiboot kernel. The next three are my return values:

- `0x3c` is 60, from `sum_of_three(10, 20, 30)`
- `0x2a` is 42, from `product_of_two(6, 7)`
- `0x63` is 99, from `max_of_two(17, 99)`

Each one appears in `eax` straight after the matching call, which is how the cdecl convention returns a value. This confirms my kernel called into C and got the correct answers back.

<img width="631" height="95" alt="image" src="https://github.com/user-attachments/assets/4d2041ee-e858-4ff7-8c57-56e8af295c4d" />

### Task 3: the framebuffer driver

The text screen on a PC is memory-mapped I/O. It's a grid of 80 x 25 cells starting at address `0x000B8000`, and each cell is 16 bits: the low byte is the ASCII character and the high byte is the colour, with the background in the top four bits and the foreground in the bottom four. So writing `0x410F` to that address puts a white `A` on a black background.

```c
static u16int make_cell(char c)
{
    return (u16int)(((u16int) attr << 8) | (u8int) c);
}
```

I declared the framebuffer pointer as `volatile`. Without it the compiler can decide that writes to an address nothing ever reads back are pointless and remove them, but here the write is what changes the screen.

The blinking cursor is controlled differently, through I/O ports (`0x3D4` for the command and `0x3D5` for the data). C has no way to run the `out` instruction, so I wrote a small assembler function, `outb`, in `io.s`. It takes the port and the byte from the stack and does the `out` for me.

```nasm
outb:
    mov al, [esp + 8]
    mov dx, [esp + 4]
    out dx, al
    ret
```

On top of these I built a small API in `frame_buffer.c`: `fb_clear`, `fb_set_color`, `fb_move(x, y)`, `fb_write_char`, `fb_write`, `fb_write_int`, `fb_write_hex`, `fb_newline` and `fb_backspace`. When the cursor goes past the last row, `fb_newline` scrolls the screen by copying every row up by one and blanking the bottom row.

The screenshot shows the Makefile building the kernel with the new files. It assembles `io.s` with `nasm`, compiles `frame_buffer.c` with the same `gcc` flags as before, and then `ld` links `loader.o`, `kmain.o`, `io.o` and `frame_buffer.o` into one `kernel.elf`.

<img width="1439" height="162" alt="image" src="https://github.com/user-attachments/assets/3e3ac9ea-8738-427e-90cd-3da039e8ffa6" />

This is the test kernel running in qemu. I wrote it to try out every function in the framebuffer API. It prints a green title, then the results of my three C functions from Task 2 (60, 42 and 99), a negative number to check that `fb_write_int` handles the sign, and a hex number to check `fb_write_hex`. After that it uses `fb_set_color` and `fb_move` to put a white-on-blue banner at column 10, row 12 and a light red line at column 10, row 14. The last line, `Done.`, is at row 20, and you can see the cursor sitting after it, which shows the cursor port code works too.

The screen is only visible in qemu's curses mode (`make run-curses`), because that's what makes qemu show the framebuffer in the terminal instead of in a separate window. The worksheet quits qemu through a telnet monitor on port 45454, but that port was already in use on the shared server. So my Makefile works out a port from my user ID instead, and I added a `make stop` rule that sends `quit` to it:

```make
PORT := $(shell echo $$((40000 + $$(id -u) % 20000)))
```

<img width="573" height="474" alt="image" src="https://github.com/user-attachments/assets/f6584a90-ee3d-4a68-8d0f-96ca82a2abc3" />

Here are the two error cases working properly. I entered `Luca` and then `10`, which is too small, and the program printed that the number must be greater than 50. For the second run I entered `100`, which is one over the highest allowed value, and it printed that the number must be less than 100. In both cases the program skips the loop, prints the message and exits, because the failed comparison jumps to the error label and then straight to the end.

<img width="725" height="162" alt="image" src="https://github.com/user-attachments/assets/3eff6eb3-8897-4aad-9bea-dae40312b3c1" />


## Part 2

### Task 1: keyboard input with interrupts

This part needed several new pieces. When a key is pressed, the keyboard raises IRQ1 on the PIC (the programmable interrupt controller). The CPU then looks up the matching handler in the IDT (the interrupt descriptor table) and jumps to it.

By default the PIC puts IRQ0 to IRQ7 on interrupt numbers 0 to 7, which clash with the CPU's own exceptions. So `pic_remap` in `pic.c` moves them to start at `0x20`, which makes the keyboard interrupt number 33. It also masks every interrupt except the keyboard. Without that, the timer (IRQ0) would fire, there would be no handler for it, and the machine would reset.

```c
outb(PIC_1_DATA, 0xFD);
outb(PIC_2_DATA, 0xFF);
```

The IDT has 256 entries, and I only fill in entry 33 with my assembly stub, `interrupt_handler_33`. The entry is marked present and set up as a 32-bit interrupt gate (type `0xE`). I changed two things from the worksheet's code. The IDT limit is the table size minus one, because that's what the CPU expects. And the code segment selector is read from the CPU with a bit of inline assembly (`mov %cs`) instead of being hard-coded to `0x08`, because GRUB sets up its own GDT and I haven't written one.

The stub in `interrupt_asm.s` pushes an error code (0 for the keyboard) and the interrupt number, then saves the registers and calls the C function `interrupt_handler`. When it returns, it restores the registers, drops the two pushed values and finishes with `iret`. I reordered the fields of `struct cpu_state` so that they match the order the registers are pushed in, otherwise the C code would read the wrong values. `load_idt` is a short assembler function that runs `lidt`, and `hardware_interrupt_enabler.s` wraps `sti` and `cli` so they can be called from C.

The keyboard driver in `keyboard.c` reads a scan code from port `0x60` and converts it to ASCII using a lookup, and it ignores key releases (a scan code with bit 7 set). After handling a key, the interrupt handler has to tell the PIC it's finished by sending `0x20` (`pic_acknowledge`), otherwise I get no more keyboard interrupts.

The screenshot is the build with all the new files: the three assembler files (`hardware_interrupt_enabler.s`, `interrupt_asm.s` and `interrupt_handlers.s`) and `interrupts.c`, `keyboard.c` and `pic.c`, all linked into `kernel.elf`.

<img width="1212" height="354" alt="image" src="https://github.com/user-attachments/assets/fcffabc7-ec43-4c80-b555-b1533a3239e1" />

For this first version the interrupt handler writes straight to the screen. Backspace calls `fb_backspace`, Enter calls `fb_newline`, and anything else goes through `fb_write_char`. To cover the worksheet's "clear the screen when appropriate" point, I made the Esc key (scan code `0x01`) clear the screen.

In the test I typed `hello worlds`, pressed Backspace to remove the extra `s`, pressed Enter, and then typed `keyboard works 123` on the next line. That shows the three cases from the worksheet working: normal characters, Backspace and Enter.

There was one problem I couldn't fully explain. When I started the OS, the first few keypresses did nothing, and I had to press a handful of random keys before the keyboard started working. After that, it worked fine for the rest of the session. I wasn't sure what was causing it. My best guess was that the keyboard controller can only hold one byte at a time, so if a stale byte was left over from GRUB, it would stop raising new interrupts until that byte was read. Later, when I added the input buffer, I made `interrupts_install_idt` read and discard any waiting bytes at startup to try to fix this, but the problem didn't go away. So I now suspect it's something in how qemu's curses display passes the first keypresses to the guest, and not my kernel, but I haven't been able to prove that.

<img width="769" height="231" alt="image" src="https://github.com/user-attachments/assets/0cd70140-69f9-454a-8b36-e6750b82d246" />

### Task 2: the input buffer, `getc()` and `readline()`

For this task I stopped the interrupt handler from drawing anything. It now only stores each character in a circular buffer, which keeps the handler short and lets the rest of the OS read the keys whenever it wants them. The buffer has a `head` (where the interrupt handler writes) and a `tail` (where `getc` reads). It's empty when the two are equal, and full when moving `head` forward one place would land on `tail`. If it's full, the new key is dropped, so it can never overflow into other memory.

```c
int input_put(char c)
{
    u32int next = (head + 1) % INPUT_BUFFER_SIZE;

    if (next == tail) {
        return 0;
    }
    buffer[head] = (u8int) c;
    head = next;
    return 1;
}
```

`getc` has to cope with two things: the buffer being empty, and the interrupt handler changing the buffer at any moment. It disables interrupts while it checks the indexes. If there's nothing to read, it runs `sti; hlt` as a single step, which puts the CPU to sleep until the next interrupt arrives, instead of spinning in a loop wasting power. `sti` only takes effect after the following instruction, so a key can't slip in between the check and the `hlt` and get missed.

`readline` calls `getc` in a loop and builds up a line in a buffer the caller gives it. Enter finishes the line, Backspace removes the last character (but never goes back past the start of the line), and anything typed after the buffer is full is ignored, so there's always room for the `'\0'` at the end.

In this version I also changed `interrupts.c` to match: the handler now calls `input_put` instead of printing, and I took out the Esc-to-clear behaviour, because a terminal shouldn't wipe the screen on a stray keypress. I also added code to `interrupts_install_idt` that reads and discards any bytes waiting in the keyboard controller, to try to fix the startup problem I described above.

The screenshot is the build, which now includes `input.c` in the `gcc` lines and `input.o` in the link step.

<img width="1863" height="366" alt="image" src="https://github.com/user-attachments/assets/486a369f-3235-48d3-9bf6-690c6cb8226d" />

To test the buffer I wrote a small kernel that calls `readline` in a loop with a deliberately tiny 16-byte line buffer, so that overflow is easy to trigger. Typing `hello` gives length 5. For the second line I typed `helpp`, which gives length 5. For the third I typed `helpp` again, pressed Backspace once and then Enter, which gives `help` with length 4, so Backspace removes the character from the stored line as well as from the screen. For the last two I typed the whole alphabet, which is 26 characters. Only the first 15 (`abcdefghijklmno`) are kept, and the length is reported as 15. That's the overflow protection working, as the 16th byte is saved for the `'\0'`.

The startup problem with the first few keypresses being ignored is still there.

<img width="616" height="581" alt="image" src="https://github.com/user-attachments/assets/b5f27b9e-e43d-457c-b656-03b391f9475f" />

### Task 3: the terminal

The shell is in `terminal.c`. It prints a `myos>` prompt, reads a line with `readline`, and hands it to an `execute` function. For the commands I used the struct suggested in the worksheet and put them in a table, so adding a new command is one extra line:

```c
struct command {
    const char *name;
    void (*function)(char *args);
    const char *description;
};
```

`execute` first skips any leading spaces and ignores an empty line, so pressing Enter on its own just gives a new prompt. It treats the first word as the command name and replaces the space after it with a `'\0'`, which means the command name and the arguments end up as two separate strings in the same buffer. It then looks the name up in the table, and if it finds a match it calls that command's function with the arguments. I wrote my own `str_equal` for the comparison, since there's no C library to use. If nothing matches, it prints a red error message and suggests typing `help`.

I implemented all five suggested commands: `help`, `echo`, `clear`, `version` and `shutdown`. `help` loops over the table and prints each name and description, so the list can never get out of date. `echo` prints its arguments, `clear` calls `fb_clear`, and `version` prints the OS version. `shutdown` prints a message, disables interrupts and then sits in a `hlt` loop, so nothing runs any more. I also changed `kmain` so that after setting up the interrupts it just calls `terminal_run`.

The screenshot is the final build, which adds `source/terminal.c` to the `gcc` lines and `terminal.o` to the link step.

<img width="1904" height="361" alt="image" src="https://github.com/user-attachments/assets/0037ff3f-5533-4902-829f-8b3f4d3171d7" />

Here the shell is running in qemu. `help` lists all five commands, and the list is generated from the command table so it always matches what's actually available. `version` prints the OS version, `echo hello from myos` prints back its arguments, and `nonsense` isn't in the table, so it shows the red unknown-command message with the hint to use `help`. The screenshot ends with `clear` typed at the prompt, and the next screenshot shows what it does.

Again, the first few keypresses are still being ignore. Not sure why...

<img width="740" height="589" alt="image" src="https://github.com/user-attachments/assets/fe15f39c-1867-4a0c-aafb-c4f376103bee" />

After `clear` the screen was empty and the prompt moved to the top, so this screenshot starts with the `shutdown` command at the very top. That shows `clear` worked, because everything from the previous screenshot is gone. `shutdown` prints a message, disables interrupts and then sits in a `hlt` loop, so after this point nothing runs any more. That's why the keyboard no longer responds, and why the cursor just sits below the message.

<img width="759" height="587" alt="image" src="https://github.com/user-attachments/assets/a5bda84e-5574-4183-911d-77e92a21a255" />

### Problems I ran into

- The worksheet's telnet monitor port (45454) was already in use on the shared server, so qemu wouldn't start. I made the port depend on my user ID instead and added `make stop` to quit qemu.
- The Makefile doesn't track header files, so whenever I changed a `.h` file I had to run `make clean` first or the old object files were reused.
- My first `grep` for the return values in Task 2 showed matches from before my kernel had started. Looking at the end of the log with `tail` instead fixed that.
- The first few keypresses after qemu starts are sometimes ignored. I tried draining the keyboard controller at startup but it didn't fix it, so I suspect it comes from qemu's curses display and not my kernel. I haven't been able to prove that.


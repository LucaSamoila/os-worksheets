SHELL   = /bin/bash
PORT   := $(shell echo $$((40000 + $$(id -u) % 20000)))

OBJECTS = source/loader.o source/kmain.o source/io.o drivers/frame_buffer.o drivers/hardware_interrupt_enabler.o drivers/interrupt_asm.o drivers/interrupt_handlers.o drivers/interrupts.o drivers/keyboard.o drivers/input.o source/terminal.o drivers/pic.o

CC      = gcc
CFLAGS  = -I. -m32 -fno-pie -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
          -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c
LDFLAGS = -T source/link.ld -melf_i386 -z noexecstack
AS      = nasm
ASFLAGS = -f elf

all: kernel.elf

kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

os.iso: kernel.elf iso/boot/grub/menu.lst
	cp kernel.elf iso/boot/kernel.elf
	cp /opt/os/stage2_eltorito iso/boot/grub/stage2_eltorito
	genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso

run: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

run-curses: os.iso
	qemu-system-i386 -display curses -monitor telnet::$(PORT),server,nowait -serial mon:stdio -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

stop:
	echo quit > /dev/tcp/localhost/$(PORT)

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

%.o: %.asm
	$(AS) $(ASFLAGS) $< -o $@

clean:
	rm -f source/*.o drivers/*.o kernel.elf os.iso iso/boot/kernel.elf iso/boot/grub/stage2_eltorito logQ.txt

.PHONY: all run run-curses stop clean

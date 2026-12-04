#include "drivers/interrupts.h"
#include "drivers/pic.h"
#include "drivers/io.h"
#include "drivers/frame_buffer.h"
#include "drivers/keyboard.h"

#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD 33
#define KEYBOARD_STATUS_PORT 0x64
#define SCAN_CODE_ESCAPE 0x01

struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
struct IDT idt;

static u16int current_code_segment(void)
{
    u16int cs;
    __asm__ volatile ("mov %%cs, %0" : "=r" (cs));
    return cs;
}

static void interrupts_init_descriptor(s32int index, u32int address)
{
    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF;
    idt_descriptors[index].offset_low = address & 0xFFFF;
    idt_descriptors[index].segment_selector = current_code_segment();
    idt_descriptors[index].reserved = 0x00;
    idt_descriptors[index].type_and_attr = (0x01 << 7) | (0x00 << 6) | (0x00 << 5) | 0xE;
}

void interrupts_install_idt(void)
{
    interrupts_init_descriptor(INTERRUPTS_KEYBOARD, (u32int) interrupt_handler_33);

    idt.address = (u32int) &idt_descriptors;
    idt.size = sizeof(struct IDTDescriptor) * INTERRUPTS_DESCRIPTOR_COUNT - 1;
    load_idt((u32int) &idt);

    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);
}

void interrupt_handler(__attribute__((unused)) struct cpu_state cpu,
                       u32int interrupt,
                       __attribute__((unused)) struct stack_state stack)
{
    u8int input;
    u8int ascii;

    switch (interrupt) {
    case INTERRUPTS_KEYBOARD:
        while (inb(KEYBOARD_STATUS_PORT) & 1) {
            input = keyboard_read_scan_code();
            if (input & 0x80) {
                continue;
            }
            if (input == SCAN_CODE_ESCAPE) {
                fb_clear();
                continue;
            }
            ascii = keyboard_scan_code_to_ascii(input);
            if (ascii == '\b') {
                fb_backspace();
            } else if (ascii == '\n') {
                fb_newline();
            } else if (ascii != 0) {
                fb_write_char((char) ascii);
            }
        }
        pic_acknowledge(interrupt);
        break;
    default:
        break;
    }
}

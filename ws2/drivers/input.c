#include "drivers/input.h"
#include "drivers/frame_buffer.h"
#include "drivers/hardware_interrupt_enabler.h"

static volatile u8int buffer[INPUT_BUFFER_SIZE];
static volatile u32int head = 0;
static volatile u32int tail = 0;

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

int input_available(void)
{
    return head != tail;
}

char getc(void)
{
    char c;

    while (1) {
        disable_hardware_interrupts();
        if (head != tail) {
            c = (char) buffer[tail];
            tail = (tail + 1) % INPUT_BUFFER_SIZE;
            enable_hardware_interrupts();
            return c;
        }
        __asm__ volatile ("sti; hlt");
    }
}

int readline(char *buf, u32int size)
{
    u32int len = 0;
    char c;

    if (buf == 0 || size == 0) {
        return -1;
    }

    while (1) {
        c = getc();

        if (c == '\n') {
            fb_newline();
            buf[len] = '\0';
            return (int) len;
        }

        if (c == '\b') {
            if (len > 0) {
                len--;
                fb_backspace();
            }
            continue;
        }

        if (len + 1 < size) {
            buf[len] = c;
            len++;
            fb_write_char(c);
        }
    }
}

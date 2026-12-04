#include "drivers/frame_buffer.h"
#include "drivers/interrupts.h"
#include "drivers/hardware_interrupt_enabler.h"
#include "source/terminal.h"

int sum_of_three(int arg1, int arg2, int arg3)
{
    return arg1 + arg2 + arg3;
}

int product_of_two(int a, int b)
{
    return a * b;
}

int max_of_two(int a, int b)
{
    return a > b ? a : b;
}

void kmain(void)
{
    fb_clear();

    interrupts_install_idt();
    enable_hardware_interrupts();

    terminal_run();
}

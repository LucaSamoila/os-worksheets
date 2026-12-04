#include "drivers/frame_buffer.h"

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

    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_write("Tiny OS framebuffer test\n\n");

    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_write("sum_of_three(10, 20, 30) = ");
    fb_write_int(sum_of_three(10, 20, 30));
    fb_write_char('\n');

    fb_write("product_of_two(6, 7) = ");
    fb_write_int(product_of_two(6, 7));
    fb_write_char('\n');

    fb_write("max_of_two(17, 99) = ");
    fb_write_int(max_of_two(17, 99));
    fb_write_char('\n');

    fb_write("A negative number: ");
    fb_write_int(-12345);
    fb_write_char('\n');

    fb_write("A hex number: ");
    fb_write_hex(0xCAFEBABE);
    fb_write_char('\n');

    fb_set_color(FB_WHITE, FB_BLUE);
    fb_move(10, 12);
    fb_write(" White on blue at column 10, row 12 ");

    fb_set_color(FB_LIGHT_RED, FB_BLACK);
    fb_move(10, 14);
    fb_write("Light red at column 10, row 14");

    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_move(0, 20);
    fb_write("Done.");
}

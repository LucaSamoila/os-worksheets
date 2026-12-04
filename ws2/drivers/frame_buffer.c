#include "drivers/frame_buffer.h"
#include "drivers/io.h"

#define FB_ADDRESS 0x000B8000
#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT 0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND 15

static volatile u16int *const fb = (volatile u16int *) FB_ADDRESS;
static u16int cursor_x = 0;
static u16int cursor_y = 0;
static u8int attr = (FB_BLACK << 4) | FB_LIGHT_GREY;

static u16int make_cell(char c)
{
    return (u16int)(((u16int) attr << 8) | (u8int) c);
}

static void update_cursor(void)
{
    u16int pos = cursor_y * FB_COLS + cursor_x;
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, (pos >> 8) & 0x00FF);
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, pos & 0x00FF);
}

static void scroll(void)
{
    u16int i;
    for (i = 0; i < (FB_ROWS - 1) * FB_COLS; i++) {
        fb[i] = fb[i + FB_COLS];
    }
    for (i = (FB_ROWS - 1) * FB_COLS; i < FB_ROWS * FB_COLS; i++) {
        fb[i] = make_cell(' ');
    }
    cursor_y = FB_ROWS - 1;
}

void fb_clear(void)
{
    u16int i;
    for (i = 0; i < FB_ROWS * FB_COLS; i++) {
        fb[i] = make_cell(' ');
    }
    cursor_x = 0;
    cursor_y = 0;
    update_cursor();
}

void fb_set_color(u8int fg, u8int bg)
{
    attr = (u8int)(((bg & 0x0F) << 4) | (fg & 0x0F));
}

void fb_move(u16int x, u16int y)
{
    if (x >= FB_COLS) {
        x = FB_COLS - 1;
    }
    if (y >= FB_ROWS) {
        y = FB_ROWS - 1;
    }
    cursor_x = x;
    cursor_y = y;
    update_cursor();
}

void fb_newline(void)
{
    cursor_x = 0;
    cursor_y++;
    if (cursor_y >= FB_ROWS) {
        scroll();
    }
    update_cursor();
}

void fb_backspace(void)
{
    if (cursor_x > 0) {
        cursor_x--;
    } else if (cursor_y > 0) {
        cursor_y--;
        cursor_x = FB_COLS - 1;
    } else {
        return;
    }
    fb[cursor_y * FB_COLS + cursor_x] = make_cell(' ');
    update_cursor();
}

void fb_write_char(char c)
{
    if (c == '\n') {
        fb_newline();
        return;
    }
    if (c == '\b') {
        fb_backspace();
        return;
    }
    fb[cursor_y * FB_COLS + cursor_x] = make_cell(c);
    cursor_x++;
    if (cursor_x >= FB_COLS) {
        fb_newline();
        return;
    }
    update_cursor();
}

void fb_write(const char *s)
{
    while (*s != '\0') {
        fb_write_char(*s);
        s++;
    }
}

void fb_write_int(s32int n)
{
    char buf[12];
    u32int v;
    int i = 0;

    if (n < 0) {
        fb_write_char('-');
        v = (u32int)(-(n + 1)) + 1u;
    } else {
        v = (u32int) n;
    }

    if (v == 0) {
        fb_write_char('0');
        return;
    }

    while (v > 0) {
        buf[i] = (char)('0' + v % 10);
        i++;
        v /= 10;
    }
    while (i > 0) {
        i--;
        fb_write_char(buf[i]);
    }
}

void fb_write_hex(u32int n)
{
    static const char digits[] = "0123456789ABCDEF";
    int i;

    fb_write("0x");
    for (i = 28; i >= 0; i -= 4) {
        fb_write_char(digits[(n >> i) & 0xF]);
    }
}

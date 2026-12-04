#ifndef INCLUDE_FRAME_BUFFER_H
#define INCLUDE_FRAME_BUFFER_H

#include "drivers/type.h"

#define FB_COLS 80
#define FB_ROWS 25

enum fb_color {
    FB_BLACK = 0,
    FB_BLUE,
    FB_GREEN,
    FB_CYAN,
    FB_RED,
    FB_MAGENTA,
    FB_BROWN,
    FB_LIGHT_GREY,
    FB_DARK_GREY,
    FB_LIGHT_BLUE,
    FB_LIGHT_GREEN,
    FB_LIGHT_CYAN,
    FB_LIGHT_RED,
    FB_LIGHT_MAGENTA,
    FB_LIGHT_BROWN,
    FB_WHITE
};

void fb_clear(void);
void fb_set_color(u8int fg, u8int bg);
void fb_move(u16int x, u16int y);
void fb_write_char(char c);
void fb_write(const char *s);
void fb_write_int(s32int n);
void fb_write_hex(u32int n);
void fb_newline(void);
void fb_backspace(void);

#endif

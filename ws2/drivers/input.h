#ifndef INCLUDE_INPUT_H
#define INCLUDE_INPUT_H

#include "drivers/type.h"

#define INPUT_BUFFER_SIZE 256

int input_put(char c);
int input_available(void);
char getc(void);
int readline(char *buf, u32int size);

#endif

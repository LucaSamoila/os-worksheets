SRC      = src
NASM     = nasm -f elf -I$(SRC)/
CC       = gcc
LDFLAGS  = -m32 -no-pie

PROGRAMS = $(SRC)/task1 $(SRC)/task1_2 \
           $(SRC)/task2_welcome $(SRC)/task2_sum $(SRC)/task2_range

all: $(PROGRAMS)

$(PROGRAMS): $(SRC)/%: $(SRC)/%.o $(SRC)/driver.o $(SRC)/asm_io.o
	$(CC) $(LDFLAGS) $(SRC)/driver.o $< $(SRC)/asm_io.o -o $@

$(SRC)/%.o: $(SRC)/%.asm $(SRC)/asm_io.inc
	$(NASM) $< -o $@

$(SRC)/driver.o: $(SRC)/driver.c
	$(CC) -m32 -c $< -o $@

clean:
	rm -f $(SRC)/*.o $(PROGRAMS)

.PHONY: all clean
.SECONDARY:
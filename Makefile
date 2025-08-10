CFLAGS = -g -Wall -Wextra -Werror

CC = cc
AS = nasm

PROGRAM = sim8086

all: $(PROGRAM)

$(PROGRAM): main.c
	$(CC) -std=c99 $(CFLAGS) -o $@ $<

clean:
	rm -f *.o $(PROGRAM)

.SUFFIXES: .asm .bin
.asm.bin:
	$(AS) -o $@ $<

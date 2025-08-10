#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#define ARRAY_LENGTH(arr) (sizeof(arr)/sizeof(*arr))

typedef struct {
	uint8_t opcode: 6,
		d: 1,
		w: 1;

	uint8_t mode: 2,
		reg: 3,
		rm: 3;
} Instruction;

static const char *WORD_REGISTERS[] = {
	[0b000] = "AX",
	[0b001] = "CX",
	[0b010] = "DX",
	[0b011] = "BX",
	[0b100] = "SP",
	[0b101] = "BP",
	[0b110] = "SI",
	[0b111] = "DI",
};

static void process_instruction(Instruction instruction) {
	if (instruction.opcode != 0b100010) {
		return;
	}
	// opcode = MOV

	const char *dreg = NULL;
	const char *sreg = NULL;
	if (instruction.w) {
		if (instruction.d) {
			dreg = WORD_REGISTERS[instruction.reg];
			sreg = WORD_REGISTERS[instruction.rm];
		} else {
			dreg = WORD_REGISTERS[instruction.rm];
			sreg = WORD_REGISTERS[instruction.reg];
		}
	}

	printf("mov %s, %s\n", dreg, sreg);
}

int main(int argc, const char **argv) {
	FILE *fp = NULL;
	if (argc > 2) {
		fprintf(stderr, "usage: %s [<binary file>]\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	else if (argc == 1) {
		fp = stdin;
	} else {
		fp = fopen(argv[1], "rb");
		if (fp == NULL) {
			perror("cannot open file");
		}
	}
	setbuf(fp, NULL);

	Instruction instructions[16] = { 0 };
	for (;;) {
		const size_t count = fread(instructions, sizeof(*instructions), ARRAY_LENGTH(instructions), fp);
		for (size_t i = 0; i < count; i++) {
			process_instruction(instructions[i]);
		}

		if (count < 16) {
			break;
		}
	}
	fclose(fp);
}

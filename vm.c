#include "vm.h"

/*
	1. write an assembly file
	2. assemble that file with asm.py into a prog.bin file
	3. run the binary with this emulator
*/

void vm_load_prog(Vm *vm, char *file_name) {
    FILE *fp;
    int prog_size;

    fp = fopen(file_name, "rb");
    if (fp == NULL) {
        printf("Error: Unable to open file \"%s\"\n", file_name);
        return;
    }
    
    fseek(fp, 0L, SEEK_END);
    prog_size = ftell(fp);
    fseek(fp, 0L, SEEK_SET);

    fread(vm->mem, sizeof(int), prog_size, fp);
    fclose(fp);
}

// OP DEST SRC/IMM8
void vm_step(Vm *vm) {
    int offset = 0;

    // vm_dump(vm);

    switch (vm->mem[vm->PC]) {
        case OP_HLT:
            vm->state = ST_HLT;
            offset = 1;
            break;
        case OP_ADD:  // add ra rc
            vm->reg[vm->mem[vm->PC + 1]] += vm->reg[vm->mem[vm->PC + 2]];
            offset = 3;
            break;
        case OP_ADDI:  // addi ra rb 13
            vm->reg[vm->mem[vm->PC + 1]] = vm->reg[vm->mem[vm->PC + 2]] + vm->mem[vm->PC + 3];
            offset = 4;
            break;
        case OP_MULT:	// mult ra rc
            vm->reg[vm->mem[vm->PC + 1]] *= vm->reg[vm->mem[vm->PC + 2]];
            offset = 3;
            break;
        case OP_MULTI:	// multi ra rb 2
            vm->reg[vm->mem[vm->PC + 1]] = vm->reg[vm->mem[vm->PC + 2]] * vm->mem[vm->PC + 3];
            offset = 4;
            break;
        case OP_PUSH:
            vm->reg[SP]++;
            vm->stack[vm->reg[SP]] = vm->reg[vm->mem[vm->PC + 1]];
            offset = 2;
            break;
        case OP_POP:
            vm->reg[vm->mem[vm->PC + 1]] = vm->stack[vm->reg[SP]];
            vm->reg[SP]--;
            offset = 2;
            break;
        case OP_LD:    // ld RA 0xFFFF  ; loads value at mem[0xFFFF] into x
            vm->reg[vm->mem[vm->PC + 1]] = vm->mem[vm->mem[vm->PC + 2]];    // NEEDS TESTED!!!
            offset = 3;
            break;
        case OP_LDI:    // ldi RA 7 ; loads imm8 7 into RA
            vm->reg[vm->mem[vm->PC + 1]] = vm->mem[vm->PC + 2];
            offset = 3;
            break;
        case OP_ST:    // st 0xFFFF ra ; stores value of ra into mem[0xFFFF]
            vm->mem[vm->mem[vm->PC + 1]] = vm->reg[vm->mem[vm->PC + 2]];
            offset = 3;
            break;
        case OP_CMP:    // cmp RA RB  ; sets vm.cond, direction works like normal comparison operators
            if (vm->reg[vm->mem[vm->PC + 1]] < vm->reg[vm->mem[vm->PC + 2]]) {
                vm->cond = C_LT;
            } else if (vm->reg[vm->mem[vm->PC + 1]] > vm->reg[vm->mem[vm->PC + 2]]) {
                vm->cond = C_GT;
            } else {
                vm->cond = C_EQU;
            }
            offset = 3;
            break;
        case OP_CMPI:   // cmp x 1
            if (vm->reg[vm->mem[vm->PC + 1]] < vm->mem[vm->PC + 2]) {
                // printf("Less Than\n");
                vm->cond = C_LT;
            } else if (vm->reg[vm->mem[vm->PC + 1]] > vm->mem[vm->PC + 2]) {
                vm->cond = C_GT;
            } else {
                vm->cond = C_EQU;
            }
            offset = 3;
            break;
        case OP_EXCH:
			int temp = vm->reg[vm->mem[vm->PC + 1]];
            vm->reg[vm->mem[vm->PC + 1]] = vm->reg[vm->mem[vm->PC + 2]];
            vm->reg[vm->mem[vm->PC + 2]] = temp;
            offset = 3;
            break;
        case OP_JMP:
            vm->PC = vm->mem[vm->PC + 1];
            offset = 0;
            break;
        // Might be worth changing the conditional jumps to jump to the value
        // at registers rather than immediates since those will likely be more
        // relevant, especially for a Forth
        case OP_JG:     // jg 0xffff    ; jumps to 0xffff if cond = C_GT, otherwise continue to next op
            if (vm->cond == C_GT) {
                vm->PC = vm->mem[vm->PC + 1];
                offset = 0;
            } else {
                offset = 2;
            }
            break;
        case OP_JL:
            if (vm->cond == C_LT) {
                vm->PC = vm->mem[vm->PC + 1];
                offset = 0;
            } else {
                offset = 2;
            }
            break;
        case OP_JE:
            if (vm->cond == C_EQU) {
                vm->PC = vm->mem[vm->PC + 1];
                offset = 0;
            } else {
                offset = 2;
            }
            break;
        case OP_CALL:	// call function_label
			// Push PC + 2 to the stack (+ 2 to get passed the address of the jmp)
			// Jump to the address at PC + 1
            vm->reg[RP]++;
            vm->rack[vm->reg[RP]] = vm->PC + 2;
            vm->PC = vm->mem[vm->PC + 1];
	    offset = 0;
            break;
        case OP_RET:
	    vm->PC = vm->rack[vm->reg[RP]];
            vm->reg[RP]--;
	    offset = 0;
            break;
        case OP_NOP:
            offset = 1;
            break;
        default:
			printf("Unknown OP %d\n", vm->mem[vm->PC]);
			vm_exception(vm, ST_UNKNOWN_OPCODE);
    }

	vm->PC += offset;
}


// vm initialization
Vm vm = {
    .PC = PROG_START,
    .reg[SP] = -1,
    .reg[RP] = -1,
    .reg[RA] = 0,
    .reg[RB] = 0,
    .reg[RC] = 0,
    .reg[RD] = 0,
    .cond = C_NULL,
    .state = ST_OK,
};


int main() {
    // SETUP
    vm_load_prog(&vm, "prog.bin");

    // EXECUTION
    while (vm.state == ST_OK) {
        vm_step(&vm);
    }

    // DEBUGGING
    vm_dump(&vm);
  
    return 0;
}

void vm_dump(Vm *vm) {
    printf("PC: 0x%04x\n", vm->PC);        
    printf("cond: %d\n", vm->cond);
    printf("RA: %d\n", vm->reg[RA]);
    printf("RB: %d\n", vm->reg[RB]);
    printf("RC: %d\n", vm->reg[RC]);
    printf("RD: %d\n", vm->reg[RD]);
    
    printf("\nStack: ");
    if (vm->reg[SP] == -1) {
        printf(" [empty]\n");
    } else {
	printf("[ ");
        for (int i = 0; i <= vm->reg[SP]; i++) {
            printf("%d ", vm->stack[i]);
        }
        printf("]\n");
    }
    
    printf("Rack:  ");
    if (vm->reg[RP] == -1) {
        printf(" [empty]\n");
    } else {
	printf("[ ");
        for (int i = 0; i <= vm->reg[RP]; i++) {
            printf("0x%04x ", vm->rack[i]);
        }
        printf("]\n");
    }
}

void vm_exception(Vm *vm, State state) {
	vm->state = state;
	vm_dump(vm);
}


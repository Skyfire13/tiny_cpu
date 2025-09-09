#include <stdio.h>
#include <stdint.h>

#define MEM_SIZE 128
#define STACK_SIZE 128
#define RSTACK_SIZE 128
#define PROG_START 0

typedef int32_t Word;

typedef struct
{
    int mem[MEM_SIZE];
    int reg[4];
    int pc;
    int ip;                     // might need to remove these registers since they live in an array now
    int w;
    int stack[STACK_SIZE];
    int rstack[RSTACK_SIZE];
    int sp;
    int rsp;
    int halted;
} Vm;

typedef enum
{
    OP_PUSH,
    OP_POP,
    // OP_PUSH_REG  Different instruction for pushing from registers
    // OP_LD        Load
    // OP_ST        Store
    OP_PEEK,
    OP_ADD,
    OP_SUB,
    OP_MULT,
    OP_LODSW,
    OP_JMP,
    OP_HALT,
} Op;

typedef enum
{
    REG_IP,
    REG_W,
    REG_SP,
    REG_RSP,
} Reg;

void vm_dump(Vm *vm)
{
    int i;

    printf("pc:  %d\n", vm->pc);
    printf("ip:  %d\n", vm->reg[REG_IP]);
    printf("w:   %d\n", vm->reg[REG_W]);
    printf("sp:  %d\n", vm->reg[REG_SP]);
    printf("rsp: %d\n", vm->reg[REG_RSP]);
    // printf("pc: %d    sp: %d    halted: %d\n", vm->pc, vm->sp, vm->halted);

    if (vm->sp >= 0)
    {
        for (i = 0; i <= vm->sp; i++)
        {
            printf("%d ", vm->stack[i]);
        }
    } else
    {
        printf("[empty]");
    }
    printf("\n\n");
}

void vm_exec_op(Vm *vm)
{
    int offset = 0;
    switch (vm->mem[vm->pc])
    {
        case OP_PUSH:
            vm->stack[++vm->sp] = vm->mem[vm->pc + 1];
            offset = 2;
            break;
        case OP_POP:
            vm->reg[vm->mem[vm->pc + 1]] = vm->stack[vm->sp--];
            offset = 2;
            break;
        case OP_ADD:
            vm->stack[vm->sp - 1] += vm->stack[vm->sp];
            vm->sp--;
            offset = 1;
            break;
        case OP_SUB:
            vm->stack[vm->sp - 1] -= vm->stack[vm->sp];
            vm->sp--;
            offset = 1;
            break;
        case OP_MULT:
            vm->stack[vm->sp - 1] *= vm->stack[vm->sp];
            vm->sp--;
            offset = 1;
            break;
        case OP_LODSW:
            vm->w = vm->ip;     // Needs tested
            vm->ip++;
            offset = 1;
            break;
        case OP_JMP:
            vm->pc = vm->mem[vm->pc + 1];
            offset = 0;
            break;
        case OP_HALT:
            vm->halted = 1;
            offset = 0;
            break;
        default:
            printf("Error: Unknown Op\n");
    }
    vm->pc += offset;
}

void vm_load_word(Vm *vm, int word)
{
    static int ld_ptr = PROG_START;
    vm->mem[ld_ptr] = word;
    ld_ptr++;
}

// Initialize VM
Vm test = {
    .pc = PROG_START,
    .ip = 0,
    .w = 0,
    .sp = -1,
    .rsp = -1,
    .halted = 0,
};

int main()
{
    vm_load_word(&test, OP_PUSH);
    vm_load_word(&test, 3);
    // vm_load_word(&test, OP_POP);
    // vm_load_word(&test, REG_W);
    
    vm_load_word(&test, OP_PUSH);
    vm_load_word(&test, 4);
    vm_load_word(&test, OP_ADD);
    vm_load_word(&test, OP_HALT);

    while(!test.halted)
    {
        vm_exec_op(&test);
    }
    vm_dump(&test);

    printf("Bye!\n");
    return 0;
}

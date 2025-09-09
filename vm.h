#include <stdio.h>

#define MEM_SIZE    65536
#define STACK_SIZE  128
#define RACK_SIZE 256
#define PROG_START  0x0000

typedef enum
{		// Implemented
    OP_HLT = 0,	// x
    OP_ADD,	// x
    OP_ADDI,	// x
    OP_MULT,	// x
    OP_MULTI,	// x
    OP_PUSH,	// x
    OP_POP,	// x
    OP_LD,	// x
    OP_LDI,	// x
    OP_ST,	// x
    OP_CMP,	// x
    OP_CMPI,	// x
    OP_EXCH,	// x
    OP_JMP,	// x
    OP_JG,
    OP_JL,
    OP_JE,
    OP_CALL,	// x
    OP_RET,	// x
    OP_NOP,	// x
} Op;

typedef enum { SP, RP, RA, RB, RC, RD, } Reg;

typedef enum
{
    C_NULL = 0,     // this might be a bad idea...
    C_EQU  = 1,
    C_GT   = 2,
    C_LT   = 3,
    // C_TRUE,
    // C_FALSE,
} Cond;

typedef enum
{
    ST_OK,
    ST_HLT,
    ST_STACK_OVERFLOW,
    ST_STACK_UNDERFLOW,
    ST_RACK_OVERFLOW,
    ST_RACK_UNDERFLOW,
    ST_UNKNOWN_OPCODE,
} State;

typedef struct
{
    int mem[MEM_SIZE];
    int PC;
    int reg[7];         // might change number of registers...
    int stack[STACK_SIZE];
    int rack[RACK_SIZE];
    int cond;
    int state;
} Vm;

void vm_dump(Vm *vm);
void vm_exception(Vm *vm, State state);


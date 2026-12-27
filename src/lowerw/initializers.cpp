// build: /O2
// Global initialisers from lowerw.obj: the operand types that the lowering of managed code uses, the size in the low
// 12 bits and the base type above, and its table of conversion opcodes. Neither the functions nor their globals have
// public names, so both carry their addresses. The stores
// keep their immediates (0, and the same opcode twice), where /O1 would write an `and` or share a register: /O2.
#include "startup.h"

extern unsigned long g_103f9d10[];     // by TupleType::GetIndex: the opcode that converts to that type

// @ 0x10295570 exact
TupleType g_103fa108(TY_FLOAT, 4);

// @ 0x10295580 exact
TupleType g_103fa124(TY_FLOAT, 8);

// @ 0x10295590 exact
TupleType g_103fa134(TY_NONE, 0);

// @ 0x102955a0 exact
TupleType g_103fa12c(TY_SIGNED, 2);

// @ 0x102955b0 exact
TupleType g_103fa10c(TY_SIGNED, 4);

// @ 0x102955c0 exact
TupleType g_103fa128(TY_SIGNED, 8);

// @ 0x102955d0 exact
TupleType g_103fa130(TY_SIGNED, 1);

// @ 0x102955e0 exact
TupleType g_103fa120(TY_POINTER, 4);

// @ 0x102955f0 exact
TupleType g_103fa114(TY_UNSIGNED, 2);

// @ 0x10295600 exact
TupleType g_103fa118(TY_UNSIGNED, 4);

// @ 0x10295610 exact
TupleType g_103fa11c(TY_UNSIGNED, 8);

// @ 0x10295620 exact
TupleType g_103fa110(TY_UNSIGNED, 1);

// @ 0x10295630 exact
TupleType g_103f99c4(TY_VOID, 0);

// The indexes left out here have no conversion opcode.
// @ 0x10295640 exact
void sub_10295640()
{
    g_103f9d10[1] = 0x644;
    g_103f9d10[2] = 0x645;
    g_103f9d10[4] = 0x646;
    g_103f9d10[6] = 0x647;
    g_103f9d10[7] = 0x64a;
    g_103f9d10[8] = 0x64b;
    g_103f9d10[10] = 0x64c;
    g_103f9d10[12] = 0x64d;
    g_103f9d10[13] = 0x648;
    g_103f9d10[14] = 0x649;
    g_103f9d10[16] = 0x4f6;
    g_103f9d10[17] = 0x4f6;
}

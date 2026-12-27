// build: /O2
// Global initialisers from lowerw.obj: the operand types that the lowering of managed code uses, the size in the low
// 12 bits and the base type above, and its table of conversion opcodes. Neither the functions nor their globals have
// public names, so both carry their addresses. The stores
// keep their immediates (0, and the same opcode twice), where /O1 would write an `and` or share a register: /O2.
#include "startup.h"
#include "typemap.h"
#include "opcodes.h"
#include "wvm_opcodes.h"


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
// What converts to the type.
// @ 0x10295640 exact
TypeMap<unsigned long> g_103f9d10(
    WVM_CONV_I1, WVM_CONV_I2, WVM_CONV_I4, WVM_CONV_I8,
    WVM_CONV_U1, WVM_CONV_U2, WVM_CONV_U4, WVM_CONV_U8,
    WVM_CONV_R4, WVM_CONV_R8, OPCODE_COUNT, OPCODE_COUNT);

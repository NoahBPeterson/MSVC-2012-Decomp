// build: /O2
// Global initialisers from lowerw.obj: the operand types that the lowering of managed code uses, the size in the low
// 12 bits and the base type above, and its table of conversion opcodes. Neither the functions nor their globals have
// public names, so both carry their addresses. The stores
// keep their immediates (0, and the same opcode twice), where /O1 would write an `and` or share a register: /O2.
extern int g_103fa108, g_103fa124;
extern int g_103fa134;
extern int g_103fa12c, g_103fa10c, g_103fa128, g_103fa130, g_103fa120;
extern int g_103fa114, g_103fa118, g_103fa11c, g_103fa110, g_103f99c4;
extern unsigned long g_103f9d10[];     // by TupleType::GetIndex: the opcode that converts to that type

// @ 0x10295570 exact
void sub_10295570()
{
    g_103fa108 = 0x5004;      // float
}

// @ 0x10295580 exact
void sub_10295580()
{
    g_103fa124 = 0x5008;      // double
}

// @ 0x10295590 exact
void sub_10295590()
{
    g_103fa134 = 0;           // no type
}

// @ 0x102955a0 exact
void sub_102955a0()
{
    g_103fa12c = 0x1002;      // signed, 2 bytes
}

// @ 0x102955b0 exact
void sub_102955b0()
{
    g_103fa10c = 0x1004;      // signed, 4 bytes
}

// @ 0x102955c0 exact
void sub_102955c0()
{
    g_103fa128 = 0x1008;      // signed, 8 bytes
}

// @ 0x102955d0 exact
void sub_102955d0()
{
    g_103fa130 = 0x1001;      // signed, 1 byte
}

// @ 0x102955e0 exact
void sub_102955e0()
{
    g_103fa120 = 0x3004;      // pointer
}

// @ 0x102955f0 exact
void sub_102955f0()
{
    g_103fa114 = 0x2002;      // unsigned, 2 bytes
}

// @ 0x10295600 exact
void sub_10295600()
{
    g_103fa118 = 0x2004;      // unsigned, 4 bytes
}

// @ 0x10295610 exact
void sub_10295610()
{
    g_103fa11c = 0x2008;      // unsigned, 8 bytes
}

// @ 0x10295620 exact
void sub_10295620()
{
    g_103fa110 = 0x2001;      // unsigned, 1 byte
}

// @ 0x10295630 exact
void sub_10295630()
{
    g_103f99c4 = 0x8000;      // void
}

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

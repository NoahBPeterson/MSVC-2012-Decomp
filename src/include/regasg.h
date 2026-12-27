// The old (2005/2008) register allocator, kept in this DLL but unused by the 2012 allocator.
#pragma once
#include "tuple.h"
#include "context.h"

// A symbol: what the allocator assigns a register to. Its type is held in the low 12 bits of field_10,
// and field_20 is the register number (below 0x160).
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char field_8;       // kind: 1 = a register operand, 3 = a spill/temporary
    unsigned char field_9;       // bit 7 = a special "must not share" property
    unsigned char field_a;
    unsigned char field_b;
    int field_c;                 // register class
    unsigned field_10;           // low 12 bits: subregister number
    int field_14;
    int field_18;
    int field_1c;
    int field_20;                // register number
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    int field_3c;
};

// One of the per-register slots the allocator keeps in a 0x64-byte table.
struct REGTEMP {
    unsigned char field_0[9];
    unsigned char field_9;       // bits: 0x10, 0x80
    unsigned char field_a[0x3c - 0x0a];
    int field_3c;                        // 0x1000000 is written here
    unsigned char pad[0x64 - 0x40];      // the slot is 0x64 bytes in all
};

// The register number and the symbol fields used by the old allocator.
struct REGSYM {
    int field_0;
    int field_4;
    unsigned char field_8;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
};

// The old allocator's thread-local working state. The register map, the per-register bit vectors and the
// temporary table all live at fixed offsets in it.
struct REGSTATE {
    unsigned char pad_0[0xda24];
    int field_da24;              // 0xda24
    unsigned char pad_1[0xdcb0 - 0xda28];
    int field_dcb0;              // 0xdcb0
    unsigned char pad_2[0xdcbc - 0xdcb4];
    int field_dcbc;              // 0xdcbc
    unsigned char pad_3[0xdcf4 - 0xdcc0];
    int field_dcf4;              // 0xdcf4
    unsigned char pad_4[0xf6d8 - 0xdcf8];
    unsigned char field_f6d8;    // 0xf6d8
    unsigned char pad_5[0x108f4 - 0xf6d9];
    tagSYM *regmap[0x160];       // 0x108f4
    int pad_10e74;               // 0x10e74
    void *sbv[0x15f];            // 0x10e78
    REGTEMP *temp;               // 0x113f4, an array of 0x160 slots of 0x64 bytes each
};

void __fastcall RegAllocate(unsigned long reg);

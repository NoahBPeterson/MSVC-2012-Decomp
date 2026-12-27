#include "p2dpc.h"

struct tagBV;
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
void __fastcall SbvSetBit(tagBV *, unsigned long);
int __fastcall IsDPDebugCodegen();
int __fastcall sub_102348a0(tagSYM *);
struct callStubInfo *__fastcall sub_102342d0();

struct tagSYM {
    int pad[6];              // 0..0x17
    int field_18;            // 0x18
    int pad1;                // 0x1c
    int field_20;            // 0x20
    int pad2[11];            // 0x24..0x4f
    unsigned char flags_50;  // 0x50
    char pad3[15];           // 0x51..0x5f
    int field_60;            // 0x60
};

struct InnerWalk {
    int pad[3];                // 0..0xb
    tagSYM *sym;               // 0xc
};

struct tagSYMWALKDATA {
    InnerWalk **inner;         // 0x0
};

// @ 0x102352f0 exact
void __fastcall DPCCodeEmitter::MarkSymToDeclCallback(tagSYMWALKDATA *walkData)
{
    tagSYM *sym = (*walkData->inner)->sym;
    if (sym->field_18)
        return;
    if (sym->flags_50 & 2)
        return;
    if (sub_102348a0(sym))
        return;
    tagSYM *tmp = (tagSYM *)sub_102342d0();
    tagBV *bv = (tagBV *)tmp->field_60;
    unsigned bit = sym->field_20;
    if (SbvTestBit(bv, bit))
        return;
    tmp = (tagSYM *)sub_102342d0();
    SbvSetBit((tagBV *)tmp->field_60, sym->field_20);
    if (!IsDPDebugCodegen())
        return;
    unsigned char flags = sym->flags_50;
    if (!(flags & 8))
        return;
    sym->flags_50 = flags | 0x20;
}

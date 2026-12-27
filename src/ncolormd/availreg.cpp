// Clearing a register's availability bits in the allocator's thread state.
#include "regasg.h"
#include "context.h"

struct tagBV;
void __fastcall SbvClrBit(tagBV *, unsigned long);

struct AvailNode {
    char pad0[0x10];
    AvailNode *next;             // +0x10
    char pad14[0xc];
    unsigned bit;                // +0x20
    unsigned kind;               // +0x24
};

// @ 0x10197f00 forced 0,1,2,3,4,7,8,9,6,5
void __fastcall NColMdClrAvailReg(unsigned long reg)
{
    AvailNode *p = (AvailNode *)((char *)((REGTEMP *&)tlsContext.registers) + reg * 0x64);
    tagBV *bv;
    while (p) {
        switch (p->kind) {
        case 8:  bv = tlsContext.registerSets[3]; break;
        case 0x10: bv = tlsContext.registerSets[2]; break;
        case 0x20: bv = tlsContext.registerSets[1]; break;
        default: bv = tlsContext.registerSets[0]; break;
        }
        SbvClrBit(bv, p->bit);
        p = p->next;
    }
}

// The registers an instruction names, added to its block's gen set (mdmisc.obj).
#include <intrin.h>
#include "context.h"
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;         // 0x00
    BitWord bits;                   // 0x04
    tagSBV *next;                   // 0x0c
};
struct tagSBVNEXTPOS {
    tagSBV *node;                   // 0x00
    BitWord remaining;              // 0x04
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;                   // 0x00
};

// An entry of the table of physical registers.
struct tagSYM {
    unsigned char field_0[0x20];
    unsigned long number;           // 0x20
    unsigned char field_24[8];
    int encoding;                   // 0x2c: the number the instruction set gives it
    unsigned char field_30[0x64 - 0x30];
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c: 1 a register, 10 a set of registers
    unsigned char field_d[0x24 - 0xd];
    tagBV *set;                     // 0x24
    tagSYM *reg;                    // 0x28
    unsigned char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

struct tagBLOCK {
    unsigned char field_0[0x24];
    unsigned long gen;              // 0x24
};

extern const unsigned long RegAttrib[];     // bit 0: a vector register
extern const BitWord BIT_clear_masks[];

tagSYM *MscGetCorrespondingXMMRegister(tagSYM *reg, int size);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);

// SbvNextEx(0, pos), which the original has inline: the next member of the set after the last one found.
static __forceinline unsigned long NextInSet(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        BitWord bits = pos->node->bits;
        pos->remaining = bits;
    }
    unsigned long word, base;
    if ((unsigned long)pos->remaining) {
        base = 0;
        word = (unsigned long)pos->remaining;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    unsigned long bit;
    if (_BitScanForward(&bit, word))
        bit += base;
    else
        bit = ~0UL;
    if (bit != ~0UL) {
        bit += pos->node->firstBit;
        pos->remaining &= BIT_clear_masks[bit & 63];
    }
    return bit;
}

// The body stands here because the original's link knew that it keeps no pointer to the position.
__declspec(noinline) unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    }
    return NextInSet(pos);
}

// The registers numbered above 16 have the upper half of the gen set.
static __forceinline int HighBank(unsigned long number)
{
    int high = number > 16 ? 16 : 0;
    // The assumption has this computed before the encoding is read, as in the original.
    __assume(high >= 0);
    return high;
}

// @ 0x1006c940 forced 0,1,2,5,6,26,27,3,4,28,29,8,9,10,11,13,17,19,20,21,23,24,7,18,14,15,25,16,22/12
void MdmAddToGenSet(Tuple *t, tagBLOCK *block)
{
    if (t->opcode == 0x3eb)
        return;
    int pass = 0;
    for (Tuple *p = t->src;; p = p->next) {
        if (!p) {
            if (pass++)
                break;
            p = t->dst;
            if (!p)
                break;
        }
        if (p->kind == 1) {
            unsigned long number = MscGetCorrespondingXMMRegister(p->reg, 0)->number;
            if (RegAttrib[number] & 1) {
                int high = HighBank(number);
                block->gen |= 1 << (tlsContext.registers[number].encoding + high);
            }
        } else if (p->kind == 10) {
            tagSBVNEXTPOS pos;
            for (unsigned long number = SbvNextEx(p->set, &pos); number != ~0UL; number = NextInSet(&pos)) {
                if (RegAttrib[number] & 1) {
                    int high = HighBank(number);
                    CContext *state = &tlsContext;
                    __assume(state != 0);
                    block->gen |= 1 << (state->registers[number].encoding + high);
                }
            }
        }
    }
}

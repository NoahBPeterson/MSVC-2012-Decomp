#include "ssa.h"

extern const unsigned long RegAttrib[];

void __fastcall SsaRemoveAllUses(Tuple *t);
int __fastcall MscMoveFMA3Src3(Tuple *t, int src);
void __fastcall SsaAddAllUses(Tuple *t);

// The opcode byte used by the register operand of an FMA instruction.
struct RegOp {
    unsigned char pad[8];           // 0x00
    unsigned char opcode;           // 0x08
};

// Decide whether the third FMA source may be swapped with the second.
// @ 0x1021f130 forced frame align pad
int __fastcall PpSsaCanSwapFMA3Srcs(Tuple *t, Tuple **out)
{
    Tuple *second = t->src->next;
    if (*out != second)
        return 0;
    Tuple *reg = second->next;
    if (*(volatile unsigned char *)&reg->kind != 1)
        return 0;
    Tuple *op = (Tuple *)*(volatile int *)&reg->field_28;
    if (!op || ((RegOp *)op)->opcode != 1)
        return 0;
    unsigned char k = *(volatile unsigned char *)&reg->kind;
    if (((1 << k) & 0x66) == 0)
        return 0;
    if (k == 1) {
        Tuple *inner = (Tuple *)*(volatile int *)&reg->field_28;
        if (inner && ((RegOp *)inner)->opcode == k) {
            if (RegAttrib[inner->field_20_u32] & 4)
                return 0;
        }
    }
    Tuple *prev = reg->prev;
    if (!prev || second->prev == prev)
        return 0;
    SsaRemoveAllUses(t);
    MscMoveFMA3Src3(t, 1);
    SsaAddAllUses(t);
    return 1;
}

// Checks whether one indirect memory access completely overlaps another.
#include "symbol.h"

struct tagSYMBASE {
    char pad_00[0x08];
    unsigned char byte_08; // 0x08
};

// __assume: tested in memory, not against the register that holds 0
static __forceinline Tuple *Dst(Tuple *t) { Tuple *d = t->dst; __assume(d != (Tuple *)1); return d; }

static __forceinline bool WalkAddSub(Tuple *def, tagSYM **outSym, long *outOff)
{
    int op = def->opcode;
    if (op != 0x52c && op != 0x52d)
        return false;
    Tuple *first = def->src;
    for (Tuple *p = first; p; p = p->next) {
        unsigned char k = p->kind;
        if (k == 2 || k == 1) {
            if (*outSym)
                return false;
            *outSym = p->sym;
        } else if (k == 7) {
            if (op == 0x52c) {
                *outOff += p->field_28;
            } else {
                if (p == first)
                    return false;
                *outOff -= p->field_28;
            }
        } else {
            return false;
        }
    }
    return true;
}

// Not 0 for the operand kinds 1 and 2. __assume keeps the whole mask in a register.
static __forceinline int RegisterMask(unsigned char k)
{
    int m = (1 << k) & 6;
    __assume(m <= 6);
    return m;
}

static __forceinline unsigned SizeOf(const Tuple *t)
{
    unsigned n = (unsigned short)t->type.bits & 0xfff; __assume(n < 0x1000); return n;
}

// @ 0x101cc630 forced copyprop L27#28 off; cse L15#5 off; copyprop L15#25 off; cse L27#5 off; reg _t2$1 ebx
int __fastcall IndirCompleteOverlap(Tuple *t1, Tuple *t2)
{
    if (Dst(t1) || Dst(t2))
        return 0;

    Tuple *b1 = t1->src;
    long off1 = t1->offset;
    long off2 = t2->offset;
    tagSYM *s1;
    tagSYM *s2;
    unsigned char k1 = b1->kind;
    int m1 = RegisterMask(k1); s2 = 0;
    if (m1 && b1->sym->value_18
        && !(k1 == 1 && b1->reg && ((tagSYMBASE *)b1->reg)->byte_08 == 1)) {
        s1 = 0;
        if (!WalkAddSub(b1->sym->value_18, &s1, &off1))
            return 0;
    } else {
        s1 = b1->sym;
    }

    if (!(s1->flags & 8))
        return 0;

    Tuple *b2 = t2->src;
    unsigned char k2 = b2->kind;
    if (RegisterMask(k2) && b2->sym->value_18) {
        if (!WalkAddSub(b2->sym->value_18, &s2, &off2))
            return 0;
    } else {
        s2 = b2->sym;
    }

    if (!(s2->flags & 8))
        return 0;

    unsigned int sz1 = SizeOf(t1);
    unsigned int sz2 = SizeOf(t2);
    if (off1 > off2 || off1 + (long)sz1 < off2 + (long)sz2)
        return 0;
    return 1;
}

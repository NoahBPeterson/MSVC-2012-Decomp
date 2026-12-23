#include "ssa.h"

struct TupleType { unsigned value; };

extern const unsigned long RegAttrib[];
extern __declspec(thread) int tls_index;
extern __declspec(thread) void *tls_113f4;
extern __declspec(thread) void *tls_114cc;

int __fastcall CCPTupCondcode(Tuple *);
unsigned char __fastcall CCPChangeCC(Tuple *, unsigned char);
int __fastcall SsaRemoveAllUses(Tuple *);
void __fastcall SsaAddAllUses(Tuple *);
void __fastcall PrependSrc(Tuple *, Tuple *);
void __fastcall PpAddCcDst(Tuple *);
void __fastcall PpSsaTupReplaceSpecificDst(Tuple *, Tuple *, Tuple *);
int __fastcall MapOpcode(int);

// A tracked indirect operand must have a kind that survives SSA, must not
// carry a reserved register, and must have a definition.
// @ 0x1007d3b0 open regalloc: the original keeps two full copies of the operand check; the build CSEs the constant 1 into ebx and shares the tail
int __fastcall PpSsaIsTrackedIndir(Tuple *t)
{
    if ((unsigned long)t->block & 0x1c00)
        return 0;
    Tuple *p = t->src;
    if (!p)
        return 1;
    unsigned char k = p->kind;
    if (((1u << k) & 0x66) == 0)
        return 0;
    if (k == 1 && p->reg && p->reg->kind == 1 && (RegAttrib[p->reg->number] & 4))
        return 0;
    if (!p->prev)
        return 0;
    p = t->dst;
    if (!p)
        return 1;
    k = p->kind;
    if (((1u << k) & 0x66) == 0)
        return 0;
    if (k == 1 && p->reg && p->reg->kind == 1 && (RegAttrib[p->reg->number] & 4))
        return 0;
    return p->prev != 0;
}

// @ 0x1007d300 open layout: the original's switch is ordered by the profile
// (0xf7, 3, 0x75, 0xa, 0x16c, 0x16d, 0x29e, 0x2b5); the build sorts the cases
bool __fastcall IsDeadStoreableOperation(Tuple *t)
{
    Tuple *d = t->dst;
    if (!d || d->kind != 6)
        return false;
    switch (t->opcode) {
    case 3:
    case 0xa:
    case 0x75:
    case 0xf7:
    case 0x29e:
    case 0x2b5:
        return true;
    case 0x16c:
    case 0x16d: {
        Tuple *interf = Tuple::FindDstRegInterf(t, (tagSYM *)((char *)tls_113f4 + 0x89e4));
        if (!interf)
            return false;
        unsigned idx = (*(unsigned *)((char *)interf + 0x14)) >> 2;
        void *table = tls_114cc;
        if (*(int *)((char *)table + idx * 0xc) != 0)
            return false;
        return Tuple::QuerySideEffectHelper(t, 1) == 0;
    }
    default:
        return false;
    }
}

// @ 0x10073580 open other: the search chain and its 100-step bound are profile-laid out; the build's loop exits differ
int __fastcall PpSsaTupDominatesIndir(Tuple *t, Tuple *second, unsigned long, Tuple *indir)
{
    if (t->field_2c == indir->field_2c)
        return FbvTestBit((tagBV *)((char *)t + 0xb8), indir->field_20);
    Tuple *stop = (Tuple *)((char *)t + 0x20);
    Tuple *p = t;
    for (int i = 0; i < 100; ++i) {
        if (p == indir || p == stop)
            return 0;
        if (i && MscIsTupCopy(p, 0)) {
            Tuple *s = p->src;
            if (s && s->kind == 1) {
                Tuple *d = p->dst;
                unsigned char dk = d->kind;
                if (dk == 6 || dk == 2 || p->condition == 0xe)
                    return 0;
            }
        }
        Tuple *cur = p->dst;
        if (cur && cur->kind == 6) {
            for (Tuple *q = cur; q; q = q->next)
                if (ItfPartialInterf(q, indir))
                    return 0;
            return 1;
        }
        p = p->next;
    }
    return 0;
}

// @ 0x10080510 open other: the profile-built jump table for condition codes
// cannot be reproduced by a plain switch in this file
int __fastcall PpSsaNotUseCarryOverflow(Tuple *t, Tuple *other, int fallback)
{
    struct DefUses { unsigned count; unsigned capacity; void *list; };
    DefUses *uses = &((DefUses *)tls_114cc)[other->field_14 >> 2];
    if (uses->count == 0)
        return 1;
    if (uses->count != 1)
        return fallback;
    Tuple *first = (Tuple *)((char *)uses->list + 4);
    unsigned char cc = (unsigned char)CCPTupCondcode(first);
    switch (cc) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13:
        CCPChangeCC(first, (unsigned char)(cc - 1));
        return 1;
    default:
        return fallback;
    }
}

// SmdByteSwitch from sizemd.obj: `idx = (byte)x; switch (idx)` where every case value fits
// in the byte type -- turn the widening convert feeding the switch selector into a plain
// assignment of the narrow type. Source shape from the 2005 decompilation (c2/sizemd.c).
#include "tuple.h"
#include <intrin.h>

struct casenode_st {
    casenode_st *next;                              // 0x0
    int field_4;
    __int64 low;                                    // 0x8: the case's range
    __int64 high;                                   // 0x10
};

struct tagSYM {
    int field_0, field_4;
    unsigned char kind;                             // 0x8
    char field_9[0xf];
    Tuple *def;                                     // 0x18
};

unsigned long MapOpcode(unsigned long);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

enum { TK_REG = 1, SYM_AUTO = 3 };

static __forceinline int IsSymbolOperand(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned short SizeOf(Tuple *t) { return (unsigned short)t->type.bits & 0xfff; }
static __forceinline Tuple *DefOf(tagSYM *s) { __assume(s != 0); return s->def; }

// @ 0x10166040 open 95% regalloc: every instruction agrees with `reg bad edi; prio bad first; reg src ecx; frame align pad; prio v#high last; reg high#high edx` forced, but for the block order and `bad = 1`: the original makes a new 1 in edi there, this build copies the 1 it holds in eax for v++ (temporary t400); splitting that lifetime by spill, prio, recalc, a profile or another spelling of the 1 did not give both
void __fastcall SmdByteSwitch(casenode_st *cases, Tuple *t, int n)
{
    int bad = 0;
    if (t->opcode != 0x510)
        return;
    Tuple *dst = t->dst;
    if (!IsSymbolOperand(dst) || dst->sym->kind != SYM_AUTO)
        return;
    Tuple *src = t->src;
    if (src->kind != TK_REG || !src->reg)
        return;
    tagSYM *sym = src->sym;
    if (sym->kind != SYM_AUTO || !DefOf(sym))
        return;
    Tuple *def = t->prev;
    if (def != DefOf(sym) || def->opcode != 0x514)
        return;
    if (SizeOf(def->src) != 1)
        return;
    int isSigned = (def->src->type.bits & 0x1f000) == 0x1000;
    while (n-- != 0 && !bad) {
        __int64 v = cases->low;
        __int64 high = cases->high;
        _ReadWriteBarrier();        // the original keeps the bound in registers over the inner loop
        for (; !bad && v <= high; v++) {
            int byte = isSigned ? (signed char)v : (unsigned char)v;
            if (v != byte)
                bad = 1;
        }
        cases = cases->next;
    }
    if (bad)
        return;
    def->opcode = MapOpcode(0x510);
    def->type = def->src->type;
    SzoRetypeLeaf(def->dst, def->src->type, 0);
    SzoRetypeLeaf(t->dst, def->src->type, 0);
    SzoRetypeLeaf(t->src, def->src->type, 0);
    t->type = def->src->type;
}

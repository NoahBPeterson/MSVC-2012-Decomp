// Propagate the escape of an operand to its reaching definitions.
// Indirect intrinsic operands can select either or both sources.
#include "tuple.h"
#include "accessors.h"

struct tagBV {
    tagBV *nextFree;
    signed char pool;
};

struct tagSYM {
    unsigned field_0;
    tagSYMBOL *fe;
    unsigned char kind;
    unsigned char flags;
    char pad_a[2];
    tagSYM *base;
    char pad_10[8];
    Tuple *def;
};

struct tagINTR_INFO {
    unsigned __int64 flags;
    char pad_8[16];
};
extern const tagINTR_INFO Intrin_attrs[];

struct tagSBVNEXTPOS {
    void *node;
    unsigned __int64 bits;
};
struct GlobalDef {
    char pad_0[20];
    int global;
};
struct GlobalState {
    char pad_0[0x5c8];
    tagBV *freeList[47];
    char pad_684[0xec28 - 0x684];
    GlobalDef *defs;
};
extern __declspec(thread) GlobalState tls_0;

// The same thread block, seen from offset 8.
struct DefState {
    char pad_8[0xec20];
    GlobalDef *defs;
};
extern __declspec(thread) DefState tls_8;

// noalias: the call does not keep the address of the position.
__declspec(noalias) unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagBV *SymReachingDefs(tagSYM *, tagBV *);
void SbvFreeList(tagBV *);
int WpaSymIsUserRestrict(tagSYM *);
int WpaSymCanBeRestrict(tagSYM *);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *);
void ItfMarkParamDeref(tagSYM *);

CHECKED_READ(def)
CHECKED_READ(sym)

// A register or symbol operand.
static __forceinline int IsRegOrSym(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100d0ba0 forced 0,15,16,1,2,6,7,23,24,25,26,27,28,31,32,33,3,4,5,29,30,17,18,8,9,10,19,20,21,22,11,13,14,12; frame align pad; corder _mask$3424 < _cursor$3379
void ProcessOprGoingGlobal(Tuple *t, tagBV *bv)
{
    if (t->operandFlags & 0x80)
        return;
    if (!t->kind)
        return;
    if (t->kind > 2) {
        if (t->kind == 3) {
            if (t->opcode == 0x4fc)
                t->sym->base->flags |= 4;
            return;
        }
        if (t->kind != 5)
            return;
        t = t->src;
    }
    if (IsRegOrSym(t) && Read_def(t->sym)) {
        Tuple *inner = Read_def(t->sym);
        if (inner->kind == 0xe || inner->opcode == 0x53d)
            return;
        if (inner->kind == 0x12) {
            unsigned number = inner->intrinNum;
            if (Intrin_attrs[number].flags & 0x10000)
                ProcessOprGoingGlobal(inner->src, bv);
            if (Intrin_attrs[number].flags & 0x20000)
                ProcessOprGoingGlobal(inner->src->next, bv);
            return;
        }
        for (Tuple *src = inner->src; src; src = src->next)
            ProcessOprGoingGlobal(src, bv);
        return;
    }

    tagSYM *sym = Read_sym(t);
    if (!(sym->flags & 8))
        return;
    tagBV *defs = SymReachingDefs(sym, bv);
    tagSBVNEXTPOS cursor;
    for (unsigned long r = SbvNextEx(defs, &cursor); r != ~0UL; r = SbvNextEx(0, &cursor)) {
        DefState *state = &tls_8;
        __assume(state != 0);
        state->defs[r].global = 1;
    }

    if (WpaSymIsUserRestrict(sym) ||
        (WpaSymCanBeRestrict(sym) && !SSGetIsWpaNoRestrict(sym->base->fe)))
        ItfMarkParamDeref(sym);
    if (defs) {
        SbvFreeList(defs);
        int pool = defs->pool;
        defs->nextFree = tls_0.freeList[pool];
        tls_0.freeList[pool] = defs;
    }
}

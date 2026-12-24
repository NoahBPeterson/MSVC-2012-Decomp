// build: ltcg /GS
#include "tuple.h"
#include "accessors.h"
#include <malloc.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct tagBV;
enum tagMEMPOOL { MP_8 = 8 };
#pragma pack(push, 4)
struct tagFBVNEXTPOS {
    unsigned __int64 *word;
    unsigned __int64 remaining;
    unsigned index;
    tagBV *vector;
};
#pragma pack(pop)
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvSetBit(tagBV *, unsigned long);
void FbvClrBit(tagBV *, unsigned long);
void FbvCopy(tagBV *, tagBV *);
void FbvZeroAll(tagBV *);
void FbvOr(tagBV *, tagBV *);
void FbvUnionMinus(tagBV *, tagBV *, tagBV *, tagBV *);
unsigned char FbvCmp(tagBV *, tagBV *);
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
unsigned char FbvTestBit(tagBV *, unsigned long);

struct Point {
    unsigned number : 29;
    unsigned flags : 3;
    unsigned char kind : 3;
};
struct tagLSRAINTERVAL {
    tagSYM *sym;
    Point start, end;
    int regId, field_18;
    int count;
    int field_20;
    Point *refs;
};
struct Global {
    char pad_0[0x38];
    unsigned index;
    tagLSRAINTERVAL *interval;
};

struct Edge {
    Edge *next;
    int field_4, field_8;
    tagBLOCK *target;
};
struct tagBLOCK {
    tagBLOCK *prev, *next;
    int field_8;
    Edge *successors;
    char pad_10[0xc];
    Tuple *first, *last;
    tagBV *uses, *defs, *liveIn, *liveOut;
    char pad_34[0x84];
    unsigned number;
};
struct tagFUNC {
    int field_0, field_4;
    tagBLOCK *blocks;
};

struct ThreadState {
    char pad_0[0xdc50];
    unsigned blockCount;
    char pad_dc54[0x10ec];
    unsigned *blockByPosition;
    char pad_ed44[0xc];
    int globalCount;
    Global **volatile globals;      // volatile: the original reads the table again for each use
};
__declspec(thread) ThreadState tls_0;

// These walks from tuple/navigation.cpp leave edx free for the interval in the caller.
__declspec(noinline) Tuple *Tuple::FindNextInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindPrevInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// The global that a bit of the live sets stands for.
static __forceinline Global *GetGlobal(int i)
{
    Global **table = tls_0.globals;
    __assume(table != 0);
    return table[i];
}

CHECKED_READ(field_2c)

static __forceinline void ExtendInterval(tagLSRAINTERVAL *iv, tagBLOCK *block)
{
    Tuple *start = block->first;
    if (!(start->flags & TUPLE_IS_INSTR))
        start = Tuple::FindNextInstrBB(start);
    if (start && iv->start.number > (unsigned)Read_field_2c(start)) {
        iv->start.number = Read_field_2c(start);
        iv->start.kind = 5;
    }
    Tuple *end = block->last;
    if (!(end->flags & TUPLE_IS_INSTR))
        end = Tuple::FindPrevInstrBB(end);
    if (end && iv->end.number < (unsigned)Read_field_2c(end)) {
        iv->end.number = Read_field_2c(end);
        iv->end.kind = 5;
    }
}

// Extend intervals across blocks where the value is live both on entry and on exit.
// @ 0x100c9320 forced 0,1,2,3,4,5,6,7,8,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,26,27,28,29,9,25,30,31,32,33,34,35,48,49,50,51,36,37,38,39,40,42,43,44,45,47/41,46; prio _iv$1 last
void LsraBuildGlobalIntervals(tagFUNC *func)
{
    tagBLOCK **blocks = (tagBLOCK **)_alloca(tls_0.blockCount * sizeof(tagBLOCK *));
    tagBV *out = FbvCreate(MP_8, tls_0.globalCount);
    tagBV *in = FbvCreate(MP_8, tls_0.globalCount);
    for (tagBLOCK *b = func->blocks->prev; b; b = b->prev) {
        // The barriers keep each store ahead of the next read of globalCount, as in the original.
        b->defs = FbvCreate(MP_8, tls_0.globalCount);
        _ReadWriteBarrier();
        b->liveOut = FbvCreate(MP_8, tls_0.globalCount);
        _ReadWriteBarrier();
        b->uses = FbvCreate(MP_8, tls_0.globalCount);
        _ReadWriteBarrier();
        b->liveIn = FbvCreate(MP_8, tls_0.globalCount);
        blocks[b->number] = b;
    }

    for (int i = 0; i < tls_0.globalCount; ++i) {
        unsigned index = GetGlobal(i)->index;
        tagLSRAINTERVAL *iv = GetGlobal(i)->interval;
        for (int j = 0; j < iv->count; ++j) {
            Point *ref = &iv->refs[j];
            tagBLOCK *b = blocks[tls_0.blockByPosition[ref->number]];
            if (ref->kind == 1)
                FbvSetBit(b->uses, index);
            else {
                FbvSetBit(b->defs, index);
                FbvClrBit(b->uses, index);
            }
        }
    }

    // The second walk allocates fresh live sets and writes the block table again.
    for (tagBLOCK *b = func->blocks->prev; b; b = b->prev) {
        b->liveOut = FbvCreate(MP_8, tls_0.globalCount);
        _ReadWriteBarrier();
        b->liveIn = FbvCreate(MP_8, tls_0.globalCount);
        FbvCopy(b->liveIn, b->uses);
        blocks[b->number] = b;
    }

    // In = (union of successor inputs minus definitions) plus uses.
    int first = 1;
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *b = func->blocks->next->next; b; b = b->next) {
            FbvZeroAll(out);
            for (Edge *e = b->successors; e; e = e->next)
                FbvOr(out, e->target->liveIn);
            if (!first && FbvCmp(out, b->liveOut))
                continue;
            FbvUnionMinus(in, out, b->defs, b->uses);
            tagBV *oldIn = b->liveIn;
            if (FbvCmp(in, oldIn) && (!first || FbvCmp(out, b->liveOut)))
                continue;
            tagBV *temp = b->liveOut;
            b->liveOut = out;
            out = temp;
            b->liveIn = in;
            in = oldIn;
            changed = 1;
        }
        first = 0;
    } while (changed == 1);

    for (tagBLOCK *b = func->blocks->prev; b; b = b->prev) {
        tagFBVNEXTPOS pos;
        for (unsigned long i = FbvNextEx(b->liveIn, &pos); i != ~0UL; i = FbvNextEx(0, &pos)) {
            if (FbvTestBit(b->liveOut, i))
                ExtendInterval(GetGlobal(i)->interval, b);
        }
    }
}

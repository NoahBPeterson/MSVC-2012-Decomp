extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// MscExpandRestoreLoc: move a restore location to the common post-dominator of the current ones.
#include "tuple.h"

struct tagBV {
    unsigned long long *words;  // 0x00
    int pool : 8;               // 0x04
    unsigned bitCount : 24;
};
struct tagARC;
struct tagSHRINKLOC;

struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagBLOCK *prev;             // 0x04
    tagARC *preds;              // 0x08
    tagARC *succs;              // 0x0c
    char field_10[4];
    tagBLOCK *dfoNext;          // 0x14
    char field_18[4];
    Tuple *first;               // 0x1c
    char field_20[4];
    unsigned long spIn;         // 0x24
    char field_28[0x74];
    tagBV *dominators;          // 0x9c
    tagBV *postDominators;      // 0xa0
    char field_a4[0x14];
    unsigned long number;       // 0xb8
};

struct tagARC {
    tagARC *next;               // 0x00
    tagARC *nextPred;           // 0x04
    tagBLOCK *source;           // 0x08
    tagBLOCK *target;           // 0x0c
};

struct tagSHRINKLOC {
    tagSHRINKLOC *next;         // 0x00
    tagBLOCK *block;            // 0x04
    int field_8;                // 0x08
    tagARC *edge;               // 0x0c
};

struct tagGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;            // 0x08
};

struct tagREGSYM { char field_0[0x2c]; int field_2c; char field_30[0x34]; };

extern __declspec(thread) unsigned long tls_dc50;       // number of blocks
extern __declspec(thread) tagREGSYM *tls_113f4;         // the registers
extern const unsigned long long BIT_masks[];

void __fastcall FbvSetAll(tagBV *bv, unsigned long bits);
void __fastcall FbvAnd(tagBV *dst, tagBV *src);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);

static __forceinline tagREGSYM *RegSym(unsigned long reg) { return &tls_113f4[reg]; }

// The register's bit in tagBLOCK::spIn. The original computes it again at each use: an if statement gives that for the
// offset, where the result of ?: would be shared, and the barrier gives it for the load.
static __forceinline unsigned long BitOf(unsigned long reg)
{
    unsigned long hi;
    _ReadWriteBarrier();
    if (reg <= 16)
        hi = 0;
    else
        hi = 16;
    return 1u << (RegSym(reg)->field_2c + hi);
}

// The same in two steps, for the loop over the locations: there the original computes the offset before it reads the
// successor's spIn. The volatile read makes c2 use the table's address as the base, as the original does.
static __forceinline unsigned long HighOffset(unsigned long reg)
{
    unsigned long hi;
    if (reg <= 16)
        hi = 0;
    else
        hi = 16;
    return hi;
}

static __forceinline unsigned long LoopBit(unsigned long reg, unsigned long hi)
{
    return 1u << ((*(tagREGSYM *volatile *)&tls_113f4)[reg].field_2c + hi);
}

static __forceinline unsigned long LoopBitOf(unsigned long reg) { return LoopBit(reg, HighOffset(reg)); }

static __forceinline int TestBit(tagBV *bv, unsigned long n)
{
    return (bv->words[n >> 6] & BIT_masks[n & 0x3f]) != 0;
}

// Is one of the locations this block?
static __forceinline int HasLocationAt(tagSHRINKLOC *list, tagBLOCK *block)
{
    for (tagSHRINKLOC *q = list; q; q = q->next)
        if (q->block == block)
            return 1;
    return 0;
}

// @ 0x10085b30 forced 0,1,2,4,3,5,6,7,20,21,8,9,17,18,19,54,55,56,51,63,64,52,53,11,12,13,14,22,23,31,32,42,34,43,44,45,46,61,47,48,49,50,36,37,15,16,62,33,35,24,25,26,27,28,57,58,70,38,40,41,65,39~,66,67,59,60,68,69,72,73,71,10/29,30; speed off; counts entry=1000 fill; reg _reg$1 edi; prio _loc$1 first; prio _arc$1 2; reg _loc$1 esi; reg _arc$1 ebx; reg _b$1#1 esi
int __fastcall MscExpandRestoreLoc(tagFUNC *f, tagBV *tmp, tagSHRINKLOC **saves,
                                   tagSHRINKLOC **restores, int *pinned, unsigned long reg)
{
    int changed = 0;
    int result = 0;

    FbvSetAll(tmp, tls_dc50);
    for (tagSHRINKLOC *p = restores[reg]; p; p = p->next)
        FbvAnd(tmp, (p->block ? p->block : p->edge->target)->postDominators);
    tagBLOCK *b;
    for (b = f->graph->first->next; b; b = b->dfoNext)
        if (TestBit(tmp, b->number))
            break;

    if (!pinned[reg]) {
        int count = 0;
        tagSHRINKLOC *p;
        for (p = restores[reg]; p; p = p->next) {
            tagARC *e = p->edge;
            if (!e) {
                e = p->block->succs;
                if (!e || e->next)
                    break;
            }
            if (e->target != b)
                break;
            count++;
        }
        if (!p) {
            for (tagARC *e = b->preds; e; e = e->nextPred)
                count--;
            if (count < 0) {
                Tuple *t = Tuple::FindPrevLabelOrInstr(b->first);
                if ((t->flags & TUPLE_IS_INSTR) && !Tuple::HasFallThrough(t))
                    pinned[reg] = 1;
                else if (HasLocationAt(restores[reg], b->prev))
                    pinned[reg] = 1;
            }
        }
    }

    if (!pinned[reg]) {
        tagSHRINKLOC *first = restores[reg];
        if (first->next || !first->block) {
            result = 1;
            for (tagSHRINKLOC *loc = restores[reg]; loc; loc = loc->next) {
                tagBLOCK *from = loc->edge ? loc->edge->source : loc->block;
                unsigned long in = from->spIn;
                if (!(in & LoopBitOf(reg))) {
                    from->spIn = in | LoopBitOf(reg);
                    changed = 1;
                } else {
                    for (tagARC *arc = from->succs; arc; arc = arc->next) {
                        tagBLOCK *to = arc->target;
                        if (to == b)
                            continue;
                        unsigned long hi = HighOffset(reg);
                        unsigned long in = to->spIn;
                        if (!(in & LoopBit(reg, hi))) {
                            to->spIn = in | LoopBitOf(reg);
                            changed = 1;
                        }
                    }
                }
            }
            if (!changed) {
                for (tagBLOCK *up = f->graph->first->next; up; up = up->dfoNext)
                    if (FbvTestBit(tmp, up->number) && !(up->spIn & BitOf(reg))) {
                        up->spIn |= BitOf(reg);
                        break;
                    }
            }
        }
    }
    return result;
}

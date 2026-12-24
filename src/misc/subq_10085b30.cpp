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

static __forceinline int TestBit(tagBV *bv, unsigned long n)
{
    return (bv->words[n >> 6] & BIT_masks[n & 0x3f]) != 0;
}

// @ 0x10085b30 open 91% regalloc: with counts and speed off everything agrees but the registers of the main loop: there the original keeps the location in esi, the arc and the constant 1 in ebx, and spills the common block and the flag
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
                if ((t->flags & TUPLE_IS_INSTR) && !Tuple::HasFallThrough(t)) {
                    pinned[reg] = 1;
                } else {
                    for (p = restores[reg]; p; p = p->next)
                        if (p->block == b->prev) {
                            pinned[reg] = 1;
                            break;
                        }
                }
            }
        }
    }

    if (!pinned[reg]) {
        tagSHRINKLOC *first = restores[reg];
        if (first->next || !first->block) {
            result = 1;
            for (tagSHRINKLOC *p = restores[reg]; p; p = p->next) {
                tagBLOCK *from = p->edge ? p->edge->source : p->block;
                unsigned long in = from->spIn;
                if (!(in & BitOf(reg))) {
                    from->spIn = in | BitOf(reg);
                    changed = 1;
                } else {
                    for (tagARC *e = from->succs; e; e = e->next) {
                        tagBLOCK *to = e->target;
                        if (to == b)
                            continue;
                        unsigned long in = to->spIn;
                        if (!(in & BitOf(reg))) {
                            to->spIn = in | BitOf(reg);
                            changed = 1;
                        }
                    }
                }
            }
            if (!changed) {
                for (b = f->graph->first->next; b; b = b->dfoNext)
                    if (FbvTestBit(tmp, b->number) && !(b->spIn & BitOf(reg))) {
                        b->spIn |= BitOf(reg);
                        break;
                    }
            }
        }
    }
    return result;
}

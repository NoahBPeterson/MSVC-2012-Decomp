// Solves the four data-flow problems of partial inlining over the blocks until nothing changes.
#include "bitvector.h"

enum tagMEMPOOL { POOL_9 = 9, POOL_12 = 0x12 };
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagARC;
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *preds;
    tagARC *succs;
    int field_10;
    int field_14;
    unsigned flags;
    Tuple *first;
    Tuple *last;
    int field_24;
    int field_28;
    tagBV *inlined;                 // 0x2c
    tagBV *upward;                  // 0x30
    tagBV *kills;                   // 0x34
    int field_38;
    tagBV *reaching;                // 0x3c
    tagBV *addressed;               // 0x40
    tagBV *escaped;                 // 0x44
    tagBV *live;                    // 0x48
    char field_4c[0x5c];
    tagBV *dominators;              // 0xa8
    char field_ac[0xc];
    unsigned long number;           // 0xb8
    char field_bc[0x14];
    __int64 frequency;              // 0xd0
};
struct tagARC {
    tagARC *next;
    tagARC *nextPred;
    tagBLOCK *from;
    tagBLOCK *to;
};
struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    tagSYMBOL *hidden;
    tagGRAPH *graph;
    char field_c[0xd8];
    unsigned flags;                 // 0xe4
    unsigned flags2;                // 0xe8
};
struct tagSBVNEXTPOS {
    int field_0;
    int field_4;
    int field_8;
};
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvFree(tagBV *bv);
static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (unsigned char)pool;
    return set;
}
tagBV *SbvCreateFrom(tagBV *bv);
void SbvFreeList(tagBV *bv);
void SbvOr(tagBV *to, tagBV *from);
void SbvMinus(tagBV *to, tagBV *from);
void SbvCopy(tagBV *to, tagBV *from);
unsigned char SbvCmp(tagBV *a, tagBV *b);
// @ 0x1017f360 forced 0,6,1,2,3,5,4,7,8,9,10,11,12,13,15,16,17,18,19,28,29,30,31,40,41,42,43,44,45,46,47,49,50,51,52,20,24,21,22,23,25,27,48,14,32,36,33,34,35,37,39,26,38; frame align pad
void PtInlIterateParamSets(tagFUNC *func)
{
    tagBLOCK *b;
    for (b = func->graph->first; b; b = b->next) {
        if (b->flags & 2)
            b->live = SbvCreateFrom(b->upward);
        if (b->flags & 1)
            b->reaching = SbvCreateFrom(b->inlined);
    }
    tagBV *set = NewSet(POOL_9);
    int changed;
    do {
        changed = 0;
        for (b = func->graph->last; b; b = b->prev) {
            if (b->flags & 2) {
                SbvFreeList(set);
                for (tagARC *arc = b->succs; arc; arc = arc->next)
                    SbvOr(set, arc->to->live);
                SbvMinus(set, b->kills);
                SbvOr(set, b->upward);
                if (!SbvCmp(set, b->live)) {
                    SbvCopy(b->live, set);
                    changed = 1;
                }
            }
        }
    } while (changed);
    do {
        changed = 0;
        for (b = func->graph->first; b; b = b->next) {
            if (b->flags & 1) {
                SbvFreeList(set);
                for (tagARC *arc = b->preds; arc; arc = arc->nextPred)
                    if (arc->from->flags & 1)
                        SbvOr(set, arc->from->reaching);
                SbvMinus(set, b->escaped);
                SbvOr(set, b->inlined);
                if (!SbvCmp(set, b->reaching)) {
                    SbvCopy(b->reaching, set);
                    changed = 1;
                }
            }
        }
    } while (changed);
    do {
        changed = 0;
        for (b = func->graph->first; b; b = b->next) {
            if (b->flags & 1) {
                SbvFreeList(set);
                for (tagARC *arc = b->preds; arc; arc = arc->nextPred)
                    if (arc->from->flags & 1)
                        SbvOr(set, arc->from->escaped);
                SbvOr(set, b->escaped);
                if (!SbvCmp(set, b->escaped)) {
                    SbvCopy(b->escaped, set);
                    changed = 1;
                }
            }
        }
    } while (changed);
    do {
        changed = 0;
        for (b = func->graph->last; b; b = b->prev) {
            if (b->flags & 2) {
                SbvFreeList(set);
                for (tagARC *arc = b->succs; arc; arc = arc->next)
                    SbvOr(set, arc->to->addressed);
                SbvOr(set, b->addressed);
                if (!SbvCmp(set, b->addressed)) {
                    SbvCopy(b->addressed, set);
                    changed = 1;
                }
            }
        }
    } while (changed);
    SbvFree(set);
}

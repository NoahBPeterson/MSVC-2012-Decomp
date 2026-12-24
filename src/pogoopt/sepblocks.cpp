// build: ltcg
// Gives each block without a code segment annotation the segment of its closest annotated dominator, and moves the
// blocks that have a segment out (pogoopt.obj). The whole-program build is what lets useDominators stay in edx over
// FindNextInstrBB and keeps the caller from folding the empty walk of the dominators into the loop's continue.
#include "tuple.h"

struct tagPOGOSEPCODE;

struct tagBV {
    unsigned bitCount;                       // 0
    int field_4;
    unsigned __int64 words[1];               // 8
};

#pragma pack(push, 4)
struct tagFBVNEXTPOS {
    tagBV *vector;
    unsigned __int64 *word;
    unsigned __int64 remaining;
    unsigned index;
};
#pragma pack(pop)

struct tagBLOCK {
    tagBLOCK *next;                          // 0
    char pad_4[0x1c - 4];
    Tuple *first;                            // 1c: the block's start tuple
    char pad_20[0x9c - 0x20];
    tagBV *dominators;                       // 9c
    char pad_a0[0xb8 - 0xa0];
    unsigned number;                         // b8
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                         // 0: the entry block
    tagBLOCK *last;                          // 4: the exit block
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;                     // 8
    char pad_c[0xe4 - 0xc];
    int flags;                               // e4
};

struct tagREGION {
    int field_0;
    int kind;                                // 4
    char pad_8[0x10 - 8];
    tagREGION *parent;                       // 10
};

extern const unsigned __int64 BIT_masks[];

unsigned long __fastcall FbvNextEx(tagBV *, tagFBVNEXTPOS *);
tagPOGOSEPCODE *__fastcall PogoOptAssignBlockToSegment(tagPOGOSEPCODE *, tagBLOCK *, tagSYMBOL *);
void __fastcall PogoOptRelocateSepCode(tagFUNC *, tagPOGOSEPCODE *);

// The next three have the code of their matched bodies (src/tuple/navigation.cpp, src/bitvect/operations.cpp,
// src/rgn/containedby.cpp): the whole-program build sees which registers they leave alone.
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

__declspec(noinline) unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit)
{
    if (!(bv->words[bit >> 6] & BIT_masks[bit & 63]))
        return 0;
    return 1;
}

static __forceinline tagREGION *ParentOf(tagREGION *r)
{
    if (r->kind == 2 || r->kind == 3 || r->kind == 7)
        return r->parent;
    return r->parent->parent;
}

__declspec(noinline) int __fastcall RgnIs1ContainedBy2(tagREGION *inner, tagREGION *outer)
{
    if (!inner || !outer)
        return 0;
    while (inner) {
        if (inner == outer || ParentOf(inner) == outer)
            return 1;
        inner = ParentOf(inner);
    }
    return 0;
}

// The segment of the closest dominator of b that has one, of those in b's region.
static __forceinline tagSYMBOL *DominatorSegment(tagBLOCK *b, tagBLOCK **blocks, tagSYMBOL **segs,
                                                 tagREGION **regions)
{
    tagSYMBOL *seg = 0;
    tagREGION *region = regions[b->number];
    tagFBVNEXTPOS pos;
    unsigned long closest;
    for (unsigned long i = FbvNextEx(b->dominators, &pos); i != -1UL; i = FbvNextEx(0, &pos)) {
        if (!segs[i])
            continue;
        if (region && regions[i] && !RgnIs1ContainedBy2(region, regions[i]))
            continue;
        if (!seg) {
            seg = segs[i];
            closest = i;
        } else if (FbvTestBit(blocks[i]->dominators, blocks[closest]->number)) {
            seg = segs[i];
            closest = i;
        }
    }
    return seg;
}

// @ 0x10215ab0 exact
void __fastcall PogoOptSeparateCodesegBlocks(tagFUNC *func, tagBLOCK **blocks, tagSYMBOL **segs, tagREGION **regions)
{
    int useDominators = 1;
    // Never read, but the original stores it: 1 here, 0 once a block got its segment.
    int first = 1;
    tagPOGOSEPCODE *list = 0;
    // Two tests, which c2 joins into one; a single mask test makes useDominators branchless.
    if ((func->flags & 0x4000000) || (func->flags & 0xa00000))
        useDominators = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        if (b == func->graph->last || !Tuple::FindNextInstrBB(b->first))
            continue;
        tagSYMBOL *seg = segs[b->number];
        // One test: with a `continue` for !useDominators inside, the empty walk skips the test of seg below.
        if (!seg && useDominators)
            seg = DominatorSegment(b, blocks, segs, regions);
        if (seg) {
            list = PogoOptAssignBlockToSegment(list, b, seg);
            if (first)
                first = 0;
        }
    }
    PogoOptRelocateSepCode(func, list);
}

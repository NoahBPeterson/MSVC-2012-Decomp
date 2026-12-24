// GoptOptimizeBlock: one block of the global optimiser's first and third pass (globopt.obj).
// The block's availability list is folded into its bit vectors (expressions intersected, aliases joined), the
// working sets of the pass are seeded from them, and every instruction of the block is optimised.  Afterwards
// compares and returns are folded and, when the block had instructions and has none left, the flow graph is marked
// for rebuilding.

// build: /O2

#include "tuple.h"

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;     // +0
    unsigned __int64 bits;      // +4
    tagSBV *next;               // +0xc
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;               // +0
    signed char pool;           // +4
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
};

struct tagFUNC {
    char field_0[0x48];
    int field_48;               // added to the line of an instruction
};

// An arc of the flow graph.
struct tagARC {
    tagARC *nextOut;            // 0x00
    tagARC *nextIn;             // 0x04
    tagBLOCK *source;           // 0x08
    tagBLOCK *destination;      // 0x0c
};

struct tagBLOCK {
    char field_0[8];
    tagARC *incoming;           // 0x08
    char field_c[0xc];
    unsigned flags;             // 0x18
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
    char field_24[0x28];
    tagBV *field_4c;            // 0x4c
    tagBV *expressionsIn;       // 0x50
    tagBV *expressionsOut;      // 0x54
    char field_58[0xc];
    tagBV *aliasesIn;           // 0x64
    tagBV *aliasesOut;          // 0x68
};

char *getmem(unsigned pool, unsigned size);
void SbvAnd(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void GoptOptimizeInstr(Tuple *t, tagBLOCK *blk, tagFUNC *func);
void GoptConstantFoldCompareBlk(tagBLOCK *blk, tagFUNC *func, int a);
void GoptConstantReturnBlk(tagBLOCK *blk, tagFUNC *);           // does not read the second argument

static __forceinline unsigned short ReadLine(Tuple *t) { __assume(t != 0); return t->line; }

// The compiler's state: the thread's block from 0x8 on; the comments give the offsets in the block itself.
struct ThreadState {
    char field_8[0x450 - 8];
    VectorPools pools;          // 0x450
    char field_5c8[0xdcb0 - 0x5c8];
    int sourceLine;             // 0xdcb0
    char field_dcb4[8];
    int line;                   // 0xdcbc
    char field_dcc0[0xde08 - 0xdcc0];
    tagBV *expressions;         // 0xde08: the working sets of the pass
    tagBV *field_de0c;          // 0xde0c
    tagBV *aliases;             // 0xde10
    char field_de14[0xde40 - 0xde14];
    Tuple *next;                // 0xde40: the instruction after the one being optimised
    char field_de44[0xc];
    unsigned char rebuildFlowGraph;     // 0xde50
    char field_de51[12];
    unsigned char foldCompares;         // 0xde5d
    unsigned char foldReturns;          // 0xde5e
};
extern __declspec(thread) ThreadState tls_8;

// The template number of the helpers below only tells the copies apart: each has a profile of its own.

// SbvAlloc's body: a refill reserves ten nodes and returns the first.
template <int N> static __forceinline tagSBV *allocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_8.pools.first[pool];
    ThreadState *state = &tls_8;
    if (node) {
        state->pools.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
        state->pools.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        state->pools.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

template <int N> static __forceinline tagSBV *insertAfter(tagBV *bv, tagSBV *prev, tagSBV *node)
{
    if (prev) {
        node->next = prev->next;
        prev->next = node;
    } else {
        node->next = bv->head;
        bv->head = node;
    }
    return node;
}

// SbvCopy's body: the old nodes are used again before the result grows.
template <int N> static __forceinline void copyVector(tagBV *dst, tagBV *src)
{
    tagSBV *p = dst->head;
    tagSBV *s = src->head;
    tagSBV *prev = p;
    while (s) {
        if (p) {
            prev = p;
            p = p->next;
        } else {
            prev = insertAfter<N>(dst, prev, allocateNode<N>(dst));
        }
        prev->firstBit = s->firstBit;
        prev->bits = s->bits;
        s = s->next;
    }
    while (p) {
        tagSBV *next = p->next;
        SbvFreeNode(dst, p);
        p = next;
    }
}

// The first ordinary instruction (kind 0xc) of a block, or null.
static __forceinline Tuple *FindInstruction(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->kind == 0xc)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// @ 0x1005a0d0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,43,44,45,46,47,38,39,40,70,57,58,59,48,49,50,51,52,53,54,55,56,71,72,60,41,42,61,62,63,64,65,66,67,68,69,73,74,78,79,80,81,82,83,84,85,86,87,75,76,77,93,94,95,96,97,88,89,90,91,92,98,102,99,100,101,103,104,105,106,107,108/109,110; conv ?GoptConstantReturnBlk@@YIXPAUtagBLOCK@@PAUtagFUNC@@@Z dead=1; shrinkwrap off; reg _line$1#1 edx; counts entry=86092000 fill L2#1=83962000/2130000 L6#1=10428000/73534000 L6#2=21670000/51864000 @23=33395000 @24=18469000 @43=1820000 @44=82142000 L27#1=48743000/361133000 L30#1=9060000/352073000 L32#1=60237000/300896000 L35#1=361133000/0 @41=82142000 @42=327734000 L42#1=9248000/74714000 L44#1=83962000/0 L46#1=30783000/53179000 @21=18469000 @22=6072000; lines docs/forced/1005a0d0.txt
void GoptOptimizeBlock(tagBLOCK *blk, tagFUNC *func)
{
    if (blk->flags & 0x2000000)
        return;

    tagARC *arc = blk->incoming;
    if (arc && !(blk->flags & 0x100000)) {
        tagBLOCK *source = arc->source;
        copyVector<1>(blk->expressionsIn, source->expressionsOut);
        copyVector<2>(blk->aliasesIn, source->aliasesOut);
        for (arc = arc->nextIn; arc; arc = arc->nextIn) {
            tagBLOCK *source = arc->source;
            SbvAnd(blk->expressionsIn, source->expressionsOut);
            SbvOr(blk->aliasesIn, source->aliasesOut);
        }
    }

    tls_8.expressions = blk->expressionsOut;
    copyVector<3>(tls_8.expressions, blk->expressionsIn);
    tls_8.aliases = blk->aliasesOut;
    copyVector<4>(tls_8.aliases, blk->aliasesIn);
    tls_8.field_de0c = blk->field_4c;

    bool hadInstructions = false;
    Tuple *last = blk->last;
    for (Tuple *t = blk->first->next; t != last; t = tls_8.next) {
        tls_8.next = t->next;
        if (t->flags & TUPLE_IS_INSTR) {
            tls_8.line = ReadLine(t);
            unsigned short line = ReadLine(t);
            if (line)
                tls_8.sourceLine = line + func->field_48;
            if (t->kind == 0xc)
                hadInstructions = true;
            GoptOptimizeInstr(t, blk, func);
            if (blk->flags & 0x2000000) {
                tls_8.rebuildFlowGraph = 1;
                return;
            }
        }
    }

    if (tls_8.foldCompares)
        GoptConstantFoldCompareBlk(blk, func, 1);
    if (tls_8.foldReturns)
        GoptConstantReturnBlk(blk, func);
    if (hadInstructions && !FindInstruction(blk->first))
        tls_8.rebuildFlowGraph = 1;
    tls_8.field_de0c = 0;
}

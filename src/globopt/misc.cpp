// Global optimisation: equivalence classes, reaching definitions and flow-arc/tuple deletion.
// build: /Oi
#include "bitvector.h"
#include "tuple.h"
#include "globopt.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(field_24)

extern const BitWord BIT_masks[];

struct tagLOOP;

tagSBV *__fastcall SbvAlloc(tagBV *bv);

struct tagGRAPH;
struct tagFLOWGRAPH;
struct tagGRAPHEDGE;
struct tagGRAPHNODE;
void __fastcall FgCorrectDominatorsGraph(tagFLOWGRAPH *graph);
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *from, tagGRAPHNODE *to);
void __fastcall GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge);
void __fastcall GoptDeleteTuples(tagBLOCK *blk, int flag);

// The operand is a register or a memory reference. The mask goes through a local: the original keeps its `and`.
static __forceinline int IsRegOrMem(Tuple *op)
{
    unsigned char kind = op->kind;
    __assume(op != 0);
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsMem(Tuple *op)
{
    unsigned char kind = op->kind;
    __assume(kind < 32);
    return kind == 2;
}

// Build the conservative set of expressions reaching the end of a loop.
// @ 0x101564e0 forced 0,7,1,2,3,4,5,8,9,10,11,12,13,14,15,16,17,20,21,19,6,18; cse L21#2 off; cse L25#2 off; frame align pad; counts entry=1000 fill; speed off; reg _slot$1#1 edx
void __fastcall GoptBuildConservativeReaching(tagLOOP *loop)
{
    struct Block {
        Block *next;
        char field_4[0x18];
        Tuple *first, *end;
        char field_24[0x44];
        tagBV *reaching;
    };
    struct Loop { char field_0[0x14]; Block *first, *last; };

    Loop *l = (Loop *)loop;
    for (Block *b = l->first; ; b = b->next) {
        if (b == l->last->next)
            return;
        for (Tuple *t = b->first->next; t != b->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            Tuple *dst = t->dst;
            if (!dst || !IsMem(dst))
                continue;
            if (!IsRegOrMem(dst) || !((tagSYM *)Read_field_24(dst))->field_1c)
                continue;
            tagSYM *sym = t->indirectSym;
            if (!sym)
                sym = (tagSYM *)Read_field_24(dst);

            unsigned bit = sym->flags_20;
            tagBV *set = l->last->reaching;
            unsigned chunk = bit & ~63u;
            // Walk links so a missing word can be inserted before the first greater one.
            tagSBV **slot = &set->head;
            tagSBV *node;
            for (;;) {
                node = *slot;
                if (node) {
                    if (node->firstBit < chunk) {
                        slot = &node->next;
                        continue;
                    }
                    if (node->firstBit == chunk)
                        break;
                }
                node = SbvAlloc(set);
                node->firstBit = chunk;
                node->next = *slot;
                *slot = node;
                break;
            }

            node->bitsLo |= (unsigned)BIT_masks[bit & 63];
            node->bitsHi |= ((const unsigned *)&BIT_masks[bit & 63])[1];
        }
    }
}

struct tagGRAPHEDGE {
    void *field_0;
    tagGRAPHEDGE *next;             // 0x04
};
struct tagGRAPHNODE {
    tagGRAPHNODE *next;
    tagGRAPHNODE *prev;             // 0x04
    tagGRAPHEDGE *preds;            // 0x08
    tagGRAPHEDGE *succs;            // 0x0c
};
// A block as the flow graph sees it.
struct FlowBlock : tagGRAPHNODE {
    char field_10[8];
    unsigned flags;                 // 0x18: 0x2000000 when its tuples are deleted
    char field_1c[0x80];
    BitWord **dominators;           // 0x9c: a bit for every block that dominates this one
    char field_a0[0x18];
    unsigned long number;           // 0xb8
};
struct tagGRAPH { tagGRAPHNODE *first; };
struct tagFLOWGRAPH : tagGRAPH {};
struct FlowFunc {
    char field_0[8];
    tagFLOWGRAPH *graph;             // 0x08
};

CHECKED_READ(rebuildGraph)

// Delete a flow arc. When the block it led to is left without predecessors, delete the tuples and arcs of every block
// that it dominates.
// @ 0x10156f10 forced 0,1,2,3,4,5,6,16,7,8,9,14,15,11,12,13,17,10; reg _arc$1 edx
void __fastcall GoptDeleteFlowArc(tagBLOCK *from, tagBLOCK *to, tagFUNC *f, int flag)
{
    FlowFunc *func = (FlowFunc *)f;
    FlowBlock *target = (FlowBlock *)to;
    if (from) {
        if (Read_rebuildGraph(&tlsContext) && !target->preds->next)
            FgCorrectDominatorsGraph(func->graph);
        GrDeleteEdge(func->graph, GrFindEdge((tagGRAPHNODE *)from, target));
    }
    if (!target->preds) {
        for (FlowBlock *block = (FlowBlock *)func->graph->first; block; block = (FlowBlock *)block->next) {
            if (block->flags & 0x2000000)
                continue;
            unsigned long number = target->number;
            if (((*block->dominators)[number >> 6] & BIT_masks[number & 63]) || (!block->preds && block->prev)) {
                block->flags |= 0x2000000;
                GoptDeleteTuples((tagBLOCK *)block, flag);
                while (tagGRAPHEDGE *arc = block->succs)
                    GrDeleteEdge(func->graph, arc);
            }
        }
    }
    tlsContext.rebuildGraph = 1;
}

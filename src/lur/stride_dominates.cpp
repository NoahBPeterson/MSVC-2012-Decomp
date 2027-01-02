// Whether the stride of a loop's induction variable runs before, or after, every use of the variable in the loop (lur.obj).
#include "lur.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct LoopBlock {
    LoopBlock *next;                // 0x00: the next block of the loop
    char field_4[0x1c - 4];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
    char field_24[0x9c - 0x24];
    tagBV *dominators;              // 0x9c
    tagBV *postDominators;          // 0xa0
    char field_a4[0xb8 - 0xa4];
    unsigned long number;           // 0xb8
};

struct VarSym {
    char field_0[0xc];
    int variable;                   // 0x0c
};

static __forceinline int SameVariable(Tuple *a, Tuple *b)
{
    return ((VarSym *)a->sym)->variable == ((VarSym *)b->sym)->variable;
}

static __forceinline LoopBlock *BlockOf(Tuple *t)
{
    Tuple *p = t->prev;
    for (;;) {
        unsigned char kind = p->kind;
        _ReadWriteBarrier();        // keeps the load of the kind apart from the comparison
        if (kind == KIND_BLOCK)
            break;
        p = p->prev;
    }
    return (LoopBlock *)p->reg;
}

// Whether the block uses the variable in an instruction other than the stride.
static __forceinline int UsesVariable(LoopBlock *block, Tuple *stride, Tuple *var)
{
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && t != stride) {
            for (Tuple *s = t->src; s; s = s->next)
                if (s->kind == 2 && SameVariable(s, var))
                    return 1;
        }
    }
    return 0;
}

// The same for the check after the stride, which does not count the instructions with opcode 0x529.
static __forceinline int UsesVariableNoPhi(LoopBlock *block, Tuple *stride, Tuple *var)
{
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && t->opcode != 0x529 && t != stride) {
            for (Tuple *s = t->src; s; s = s->next)
                if (s->kind == 2 && SameVariable(s, var))
                    return 1;
        }
    }
    return 0;
}

// @ 0x10087010 forced 0,2,1,3,7,4,6,8,10,11,26,34,35,27,28,29,33,30,31,32,37,36,38,39,5,9,40,12,13,14,16,17,18,19,22,23,24,25,20,21~,15
int __fastcall LurStrideDominates(tagLOOP *loop, Tuple *stride, Tuple *var)
{
    LoopBlock *home = BlockOf(stride);
    for (tagBLOCKLIST *e = loop->exits; e; e = e->next)
        if (e->block != loop->latch && !FbvTestBit(((LoopBlock *)e->block)->dominators, home->number))
            return 0;

    LoopBlock *end = ((LoopBlock *)loop->latch)->next;
    for (LoopBlock *block = (LoopBlock *)loop->header; block != end; block = block->next) {
        if (block == home) {
            // No use may stand before the stride.
            int seen = 0;
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (t == stride) {
                    seen = 1;
                } else if ((t->flags & TUPLE_IS_INSTR) && t->opcode != 0x529) {
                    for (Tuple *s = t->src; s; s = s->next)
                        if (s->kind == 2 && SameVariable(s, var) && !seen)
                            return 0;
                }
            }
        }
        if (UsesVariable(block, stride, var) && !FbvTestBit(block->dominators, home->number)) {
            return 0;
        }
    }
    return 1;
}

// @ 0x10089f30 forced 0,2,1,3,8,4,7,9,11,12,13,14,15,17,18,19,20,23,24,25,26,39,40,41,35,36,37,27,28,29,30,34,31,33,32,38,10,21,22~,16,5,6~
int __fastcall LurStridePostDominatesFullAnalysis(tagLOOP *loop, Tuple *stride, Tuple *var)
{
    LoopBlock *home = BlockOf(stride);
    for (tagBLOCKLIST *e = loop->exits; e; e = e->next) {
        LoopBlock *exit = (LoopBlock *)e->block;
        if (exit != (LoopBlock *)loop->latch &&
            (exit == home || !FbvTestBit(home->dominators, exit->number)))
            return 0;
    }

    LoopBlock *end = ((LoopBlock *)loop->latch)->next;
    for (LoopBlock *block = (LoopBlock *)loop->header; block != end; block = block->next) {
        if (block == home) {
            // No use may stand after the stride.
            int seen = 0;
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (t == stride) {
                    seen = 1;
                } else if ((t->flags & TUPLE_IS_INSTR) && t->opcode != 0x529) {
                    for (Tuple *s = t->src; s; s = s->next)
                        if (s->kind == 2 && SameVariable(s, var) && seen)
                            return 0;
                }
            }
        } else if (UsesVariableNoPhi(block, stride, var) && !FbvTestBit(block->postDominators, home->number)) {
            return 0;
        }
    }
    return 1;
}

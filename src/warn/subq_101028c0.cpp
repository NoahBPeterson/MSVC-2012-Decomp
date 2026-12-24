// @ 0x101028c0 forced 0,3,4,5,6,7,8,9,10,11,12,17,1,2,18,13,14/15,16,19,20,21,22,23; counts entry=100000 fill; speed off
// build: ltcg
#include "tuple.h"

struct tagSYMBOL;
struct tagBV;
struct tagBLOCK;
struct tagNATURALLOOP;
struct LoopBlock {
    tagBLOCK *block;
    LoopBlock *next;
};
struct tagNATURALLOOP {
    char field_0[8];
    tagNATURALLOOP *next;
    LoopBlock *blocks;
};
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *destination;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    char field_10[0xc];
    Tuple *marker, *last;
    char field_24[0x8c];
    tagNATURALLOOP *loop;
    int field_b4;
    int number;
};
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char kind;
    char field_9[3];
    tagSYM *root, *next;
    int field_14;
    Tuple *definition;
    char field_1c[8];
    int size, offset;
    char field_2c[0xc];
    unsigned long index;
    char field_3c[0x28];
};
int WrnKnowableValueAnalysis(Tuple *value, Tuple *at, __int64 &result, unsigned depth);
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int isSigned, unsigned size, unsigned char cond);
// The real body; noinline keeps the call, and the whole-program link learns
// from it that the call keeps edx (the block pointer).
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
#define IsBranchOpcode(op) ((op) == 0x54d || (op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f && (op) != 0x6ae && (op) != 0x6af)
// Whether a loop may not iterate: the branch in front of the loop header is
// compared when both of its values are knowable.
int __fastcall WrnGetLoopMayNotIter(tagNATURALLOOP *loop)
{
    tagBLOCK *block = loop->blocks->block;
    Tuple *t = Tuple::FindPrevInstrBB(block->last);
    if (!t || t->kind != 0x11)
        return 1;
    // The assumption keeps the compare apart from the zero of `at` below.
    int other = t->field_3c;
    __assume(other >= 0);
    if (!other && !IsBranchOpcode((unsigned)t->opcode))
        return 1;
    tagSYM *sym = t->src->next->sym;
    Tuple *def = sym->definition;
    tagBLOCK *at = 0;
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIn) {
        if (arc->source->loop == loop)
            continue;
        if (at)
            return 1;
        at = arc->source;
    }
    if (!at)
        return 1;
    __int64 a, b;
    Tuple *src = def->src;
    Tuple *last = at->last;
    if (!WrnKnowableValueAnalysis(src, last, a, 0xa) || !WrnKnowableValueAnalysis(src->next, last, b, 0xa))
        return 1;
    return GoptIntCmpEval(a, b, (def->type.bits & 0x1f000) == 0x1000, (unsigned short)def->type.bits & 0xfff,
                          t->condition & 0x1f);
}

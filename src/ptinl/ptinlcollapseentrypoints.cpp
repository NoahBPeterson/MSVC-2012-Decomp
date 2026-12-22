// build: ltcg
// Removes the entry blocks that only jump on, redirecting their predecessors and merging duplicate entries in the list.
#include "tuple.h"
struct tagBV { int field_0; unsigned char pool; };
struct tagARC { tagARC *nextOut; tagARC *nextIn; tagBLOCK *source; tagBLOCK *sink; };
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    int field_10, field_14;
    unsigned flags;
    Tuple *marker;
    Tuple *last;
    int field_24, field_28;
    tagBV *field_2c, *field_30, *field_34;
    int field_38, field_3c;
    tagBV *field_40, *field_44;
    char field_48[0x70];
    int number;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC { tagSYMBOL *symbol; int field_4; tagFLOWGRAPH *graph; };
// An unconditional branch: no condition list, and its opcode is a plain or extended goto.
static __forceinline bool IsGoto(Tuple *t)
{
    if (t->kind != 0x11 || t->field_3c)
        return false;
    unsigned op = t->opcode;
    return op != 0x54d && (op <= 0x5bb || (unsigned)t->opcode >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af);
}
// These walks from tuple/navigation.cpp leave edx alone for the caller.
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
struct tagBLOCKLIST { tagBLOCK *block; tagBLOCKLIST *next; };
struct tagGRAPH;
struct tagGRAPHEDGE;
void PtInlRedirect(tagFUNC *, tagARC *, tagBLOCK *);
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
void FgDeleteBlockAndTuples(tagFUNC *, tagBLOCK *);
// @ 0x1017d820 forced 0,24/1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,19,18,20,21,22,23; frame align pad
void PtInlCollapseEntryPoints(tagFUNC *func, tagBLOCKLIST **list, unsigned long *count)
{
    if (*count < 2)
        return;
    tagBLOCKLIST *prev = 0;
    tagBLOCKLIST *next;
    for (tagBLOCKLIST *entry = *list; entry; entry = next) {
        tagBLOCK *block = entry->block;
        next = entry->next;
        unsigned flags = block->flags;
        if (!(flags & 0x10))
            continue;
        Tuple *t = Tuple::FindNextInstrBB(block->marker);
        if (t && !IsGoto(t))
            continue;
        block->flags = flags & ~2;
        tagBLOCK *dest = block->outgoing->sink;
        PtInlRedirect(func, block->incoming, dest);
        GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)block->outgoing);
        tagBLOCKLIST *found;
        for (found = *list; found; found = found->next)
            if (found->block == dest)
                break;
        if (found) {
            if (prev)
                prev->next = next;
            else
                *list = next;
            (*count)--;
        } else
            entry->block = dest;
        prev = entry;
        FgDeleteBlockAndTuples(func, block);
    }
}

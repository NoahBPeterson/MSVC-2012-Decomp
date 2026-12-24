// build: ltcg
// Vectoriser: loop distribution. Find the statements of an inner loop that could go into loops of their own.
#include "vect.h"
#include "flowblocks.h"

extern "C" void __fastcall sub_101a9de0(tagFUNC *func, Tuple *t, tagBLOCK *block);
bool __fastcall VECT_ControlDependenceDistributable(Tuple *t, tagBLOCK *target);
bool __fastcall VECT_ScalarDependenceDistributable(Tuple *t, tagBLOCK *a, tagBLOCK *b);
bool __fastcall VECT_BranchSpansStmt(tagBLOCK *a, tagBLOCK *b, Tuple *t);

// The uses of a definition that the dependence analysis found.
struct DistUse {
    char field_0[0x10];
    DistUse *next;                                  // 0x10
    int field_14;
    Tuple *user;                                    // 0x18
    int field_1c;
    int level;                                      // 0x20, of the loop that carries the dependence
    char field_24[8];
    unsigned char ignored;                          // 0x2c
};
struct DistUseList {
    int field_0;
    DistUse *first;                                 // 0x04
};
struct DistDef {
    char field_0[0x10];
    DistUseList *uses;                              // 0x10
};

// The loop's record (Tuple::field_3c), as far as this function reads it.
struct DistTail {
    char field_0[0x18];
    Tuple *last;                                    // 0x18
};
struct DistInfo {
    char field_0[0x24];
    Tuple *firstMarker;                             // 0x24, its field_28: the first block of the body
    int field_28;
    Tuple *endMarker;                               // 0x2c, its field_28: the block after the body
    int field_30;
    int level;                                      // 0x34
    char field_38[0x1c];
    DistTail *tail;                                 // 0x54
};

// The block an instruction or a marker belongs to.
#define BlockOf(t) ((tagBLOCK *)(t)->field_2c)
#define MarkedBlock(t) ((tagBLOCK *)(t)->field_28)

// The bodies of these callees are here (they stand in tuple/search.cpp, tuple/instrblock.cpp and vect/control.cpp)
// because the original knows which registers they leave alone.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == 0x19)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

struct SpanLoop {
    char pad[0x28];
    tagBLOCK *field_28;
};
struct SpanCond {
    char pad[0x2c];
    SpanLoop *field_2c;
};
__declspec(noinline) bool __fastcall VECT_BranchSpansStmt(tagBLOCK *branch, tagBLOCK *stmt, Tuple *t)
{
    int number = branch->number;
    if (number == stmt->number)
        return true;
    tagBLOCK *stop = ((SpanCond *)t->field_3c)->field_2c->field_28;
    tagBLOCK *p = stmt->next;
    while (p != stop) {
        if (p->number == number)
            return true;
        p = p->next;
    }
    return false;
}

#pragma pack(push, 1)
struct VectBranchChain {
    char pad[0x37];
    Tuple *field_37;
};
#pragma pack(pop)

__declspec(noinline) bool __fastcall VECT_ControlDependenceDistributable(Tuple *t, tagBLOCK *target)
{
    DistInfo *info = (DistInfo *)t->field_3c;
    tagBLOCK *end = MarkedBlock(info->endMarker);
    tagBLOCK *p = MarkedBlock(info->firstMarker);
    while (p != end) {
        if (p->number >= target->number)
            return true;
        Tuple *last = p->last;
        if (last->prev->kind == 0x11) {
            VectBranchChain *chain = (VectBranchChain *)last->prev->src->field_24;
            if (VECT_BranchSpansStmt(Tuple::FindBlock(chain->field_37), target, t))
                return false;
        }
        if (last->prev->kind == 0x1f)
            p = MarkedBlock(last->prev->next);
        else
            p = p->next;
    }
    return false;
}

// Accessors: a value known not to be null is read again at each use, as the original does.
static __forceinline DistInfo *InfoOf(Tuple *t) { DistInfo *info = (DistInfo *)t->field_3c; __assume(info != 0); return info; }
static __forceinline DistTail *TailOf(DistInfo *info) { DistTail *tail = info->tail; __assume(tail != 0); return tail; }
static __forceinline Tuple *LastOf(DistTail *tail) { Tuple *last = tail->last; __assume(last != 0); return last; }
static __forceinline Tuple *FirstMarkerOf(DistInfo *info) { Tuple *marker = info->firstMarker; __assume(marker != 0); return marker; }
static __forceinline tagBLOCK *BlockMarkedBy(Tuple *marker) { tagBLOCK *block = MarkedBlock(marker); __assume(block != 0); return block; }
static __forceinline Tuple *PrevOf(Tuple *t) { Tuple *prev = t->prev; __assume(prev != 0); return prev; }

static __forceinline int NumberOf(tagBLOCK *block) { int number = block->number; __assume(number >= 0); return number; }

// Loads the byte into a register of its own before the test, as the original does.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 0x40);
    return kind;
}

// @ 0x101ea8f0 forced 0,3,4,1,5,6,15,16,18,22,23,27,28,19,20,21,29,30,31,36,39,40,41,42,47,48,49,37,38,7,8,9,10,17,11,12,13,14,24,25,26,32,33,34,35,43,44,50,51,52,53,45,46,2; speed off; counts entry=1000000 fill; prio _use 3; reg _use edi; reg _leaf edi; reg _def edi; cse L55#5 off; frame align pad; reg _marker$1#2 edx; reg _info$1#2 eax; reg _block$1#3 eax; order 0 9 < 11 < 12 < 13 < 14 < 8
void __fastcall VECT_DistributeInner(tagFUNC *func, Tuple *t, int)
{
    DistInfo *info = (DistInfo *)t->field_3c;
    int minNumber = 0x7fffffff;
    bool splitBefore = false;
    int maxNumber = 0;
    tagBLOCK *minBlock = 0;
    tagBLOCK *maxBlock = 0;
    Tuple *first = Tuple::FindNextInstr(info->firstMarker);
    if (first && first->opcode == 0x529)
        return;
    tagBLOCK *end = MarkedBlock(info->endMarker);
    tagBLOCK *p = MarkedBlock(info->firstMarker);
    while (p != end) {
        for (Tuple *ins = p->marker->next; ins != p->last; ins = ins->next) {
            if (!(ins->flags & TUPLE_IS_INSTR))
                continue;
            Tuple *leaf;
            if (ins->opcode == 0x512) {
                leaf = ins->src;
            } else if (ins->opcode == 0x510) {
                leaf = ins->dst;
                if (leaf->kind != 6)
                    continue;
            } else {
                continue;
            }
            if (!leaf)
                continue;
            DistDef *def = (DistDef *)leaf->prev;
            if (!def)
                continue;
            DistUseList *uses = def->uses;
            if (!uses)
                continue;
            for (DistUse *use = uses->first; use; use = use->next) {
                if (use->ignored)
                    continue;
                tagBLOCK *block = BlockOf(use->user);
                if (use->level < info->level)
                    continue;
                tagBLOCK *insBlock = BlockOf(ins);
                if (NumberOf(block) > insBlock->number)
                    continue;
                if (block->number < minNumber) {
                    minNumber = block->number;
                    minBlock = block;
                }
                if (p->number > maxNumber) {
                    maxNumber = p->number;
                    maxBlock = p;
                }
            }
        }
        if (KindOf(PrevOf(p->last)) == 0x1f)
            p = MarkedBlock(PrevOf(p->last)->next);
        else
            p = p->next;
    }
    if (!maxBlock || !minBlock || maxBlock == minBlock)
        return;
    if (maxBlock->number >= Tuple::FindBlock(LastOf(TailOf(InfoOf(t))))->number)
        return;
    if (!Tuple::FindNextInstr(maxBlock->last))
        return;
    if (!VECT_ControlDependenceDistributable(t, maxBlock->next))
        return;
    if (!VECT_ScalarDependenceDistributable(t, maxBlock->next, Tuple::FindBlock(LastOf(TailOf(InfoOf(t))))))
        return;
    if (minBlock->number > BlockMarkedBy(FirstMarkerOf(InfoOf(t)))->number &&
        Tuple::FindPrevInstr(minBlock->marker) && VECT_ControlDependenceDistributable(t, minBlock)) {
        if (!VECT_ScalarDependenceDistributable(t, BlockMarkedBy(FirstMarkerOf(InfoOf(t))), minBlock->prev))
            return;
        if (!VECT_ScalarDependenceDistributable(t, minBlock, maxBlock))
            return;
        splitBefore = true;
    }
    sub_101a9de0(func, t, maxBlock->next);
    if (splitBefore)
        sub_101a9de0(func, t, minBlock);
}

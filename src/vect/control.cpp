// build: ltcg
// Vectoriser: control dependence.
#include "vect.h"
#include "flowblocks.h"

bool __fastcall VECT_BranchSpansStmt(tagBLOCK *a, tagBLOCK *b, Tuple *t);

// A loop's boundary record as stored in Tuple::field_3c.
struct VectLoopBoundary {
    char pad[0x28];
    tagBLOCK *field_28;
};

// A label/branch chain reached through a branch's source.
#pragma pack(push, 1)
struct VectBranchChain {
    char pad[0x37];
    Tuple *field_37;
};
#pragma pack(pop)

// Its body stands in tuple/instrblock.cpp. It is here because the linked caller keeps `target` in edx over the call.
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == 0x19)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

// Likewise, from vect/branch.cpp.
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

// The tuple before `t`, and its kind, read again at each use: the assertions keep c2 from sharing the reads.
static __forceinline Tuple *PrevOf(Tuple *t)
{
    __assume(t != 0);
    return t->prev;
}
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// @ 0x101a3fa0 forced 0,1,2,3,4,6,8,5,10,9,11,7; cse L16#2 off; cse L18#2 off; reg _branch$1 ecx; reg _chain$1 eax; spill _target$1
bool __fastcall VECT_ControlDependenceDistributable(Tuple *t, tagBLOCK *target)
{
    VectInfo *info = (VectInfo *)t->field_3c;
    tagBLOCK *end = (*(VectLoopBoundary **)((char *)info + 0x2c))->field_28;
    tagBLOCK *p = (*(VectLoopBoundary **)((char *)info + 0x24))->field_28;
    while (p != end) {
        if (p->number >= target->number)
            return true;
        Tuple *last = p->last;
        Tuple *branch = PrevOf(last);
        if (branch->kind == 0x11) {
            VectBranchChain *chain = (VectBranchChain *)branch->src->field_24;
            tagBLOCK *source = Tuple::FindBlock(chain->field_37);
            if (VECT_BranchSpansStmt(source, target, t))
                return false;
        }
        if (KindOf(PrevOf(last)) == 0x1f) {
            // The threaded list holds a boundary record with the next block at +0x28.
            p = ((VectLoopBoundary *)PrevOf(last)->next)->field_28;
        } else {
            p = p->next;
        }
    }
    return false;
}

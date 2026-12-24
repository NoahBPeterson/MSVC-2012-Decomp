// build: ltcg
// Does a memory reference of a loop depend on another one across iterations?
#include "statements_b163.h"

// Another reference that depends on this one.
struct Dependence {
    char field_0[0x10];
    Dependence *next;
    int field_14;
    Tuple *other;                  // 0x18
    int field_1c;
    int level;                     // 0x20
    char field_24[8];
    bool field_2c;
};
struct DepRef { int field_0; Dependence *first; };
struct DepLeaf { char field_0[0x10]; DepRef *ref; };

// Its body stands in tuple/instrblock.cpp. It is here because the caller keeps a value in edx over the call.
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == KIND_BLOCK)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

// @ 0x101a3ef0 forced reg s24 edx; reg _leaf$1 esi
bool __fastcall sub_101a3ef0(Tuple *t, Tuple *loop, bool backwardOnly)
{
    bool isLoad = false;
    Tuple *mem;                    // not set for other instructions
    if (t->opcode == 0x512) {
        mem = t->src;
        isLoad = true;
    } else if (t->opcode == 0x510 && KindOf(t->dst) == 6) {
        mem = t->dst;
    }
    DepLeaf *leaf = (DepLeaf *)mem->prev;
    if (leaf && leaf->ref) {
        for (Dependence *d = leaf->ref->first; d; d = d->next) {
            if (!d->field_2c && d->level >= LoopOf(loop)->level) {
                if (!backwardOnly)
                    return true;
                int here = Tuple::FindBlock(t)->order;
                int there = Tuple::FindBlock(d->other)->order;
                bool before = there < here;
                if (there == here) {
                    if (isLoad)
                        continue;
                    before = true;
                }
                if (before)
                    return true;
            }
        }
    }
    return false;
}

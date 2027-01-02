// build: ltcg
// Vectoriser: is there anything in a loop that keeps its length from being computed before it runs?
#include "block.h"
#include "tuple.h"
struct LoopInfo;

struct Coefficient {
    Coefficient *next;
    Tuple *iv;
};

struct LoopInfo {
    char field_0[0x24];
    Tuple *first;                   // 0x24
    char field_28[0x80];
    Coefficient *lowerCoefficients; // 0xa8
    Coefficient *upperCoefficients; // 0xac
};

bool VNF_IsTriangularLoop(Tuple *);

// Is there a call or a triangular loop in the loop's blocks?
// @ 0x101e8a90 exact
bool sub_101e8a90(Tuple *loop)
{
    tagBLOCK *end = loop->next->blockOf;
    for (tagBLOCK *b = ((LoopInfo *)loop->loop)->first->blockOf; b && b != end; b = b->next) {
        for (Tuple *t = b->start->next; t != b->end; t = t->next) {
            if (t->flags & 1) {
                if (t->kind == 0xe)
                    return true;
                if (t->kind == 0x1f && VNF_IsTriangularLoop(t))
                    return true;
            }
        }
    }
    return false;
}

// The callee's body (its marker is in vect_vnf/loops.cpp): the link sees that it leaves edx alone.
bool VNF_IsTriangularLoop(Tuple *t)
{
    LoopInfo *info = (LoopInfo *)t->loop;
    Coefficient *c;
    for (c = info->lowerCoefficients; c; c = c->next) {
        if (c->iv)
            return true;
    }
    for (c = info->upperCoefficients; c; c = c->next) {
        if (c->iv)
            return true;
    }
    return false;
}

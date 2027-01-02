// Building the vectoriser's do-loop forest.
#include "func.h"
#include "block.h"
#include "tuple.h"
struct VectInfoRec;

struct VectInfoRec {
    char pad[0x24];
    Tuple *field_24;                        // +0x24
    char pad2[0x40];
    Tuple *inner;                           // +0x68
    Tuple *sibling;                         // +0x6c
    Tuple *outer;                           // +0x70
    char rest[0x38];
    int field_ac;                           // +0xac
    void set_outer(Tuple *v) { outer = v; }
};


typedef Tuple *(__fastcall *VNFWalkCallback)(tagFUNC *, Tuple *);
void __fastcall VNF_ConstructDoLoopGraphHelper(Tuple *);
void __fastcall VNF_WalkLoopsHelper(tagFUNC *, Tuple *, VNFWalkCallback);
Tuple *__fastcall sub_101639d0(tagFUNC *, Tuple *);

// @ 0x10104f60 exact
void __fastcall VNF_ConstructDoLoopGraphHelper(Tuple *t)
{
    while (t) {
        VectInfoRec **loop = (VectInfoRec **)&t->field_3c_ptr;
        VectInfoRec *info = *loop;
        Tuple *inner = Tuple::FindNextOpcode(info->field_24, 0x556);
        info->inner = inner;
        while (inner) {
            ((VectInfoRec *)inner->field_3c_ptr)->outer = t;
            VNF_ConstructDoLoopGraphHelper(inner);
            inner = Tuple::FindNextOpcode(inner, 0x556);
        }
        t = Tuple::FindNextOpcode(t, 0x556);
        (*loop)->sibling = t;
    }
}

// @ 0x10163790 exact
void __fastcall VNF_ConstructDoLoopGraph(tagFUNC *func, unsigned char flag)
{
    Tuple *t = Tuple::FindNextOpcode(func->graph->first->marker, 0x556);
    func->loops_10 = t;
    if (t) {
        ((VectInfoRec *)t->field_3c_ptr)->outer = 0;
        VNF_ConstructDoLoopGraphHelper(t);
    }
    if (!flag)
        return;
    for (tagBLOCK *b = func->graph->first; b; b = b->next)
        b->loop_int = 0;
    VNF_WalkLoopsHelper(func, func->loops_10, sub_101639d0);
}

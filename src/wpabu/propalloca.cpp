// Propagates the alloca flag from callees to a call-graph node.
#include "fesymbol.h"
#pragma pack(push, 1)
#pragma pack(pop)

struct tagCALLGRAPHNODE;

struct CallEdge {
    CallEdge *next;           // 0x00
    char pad_04[0x08];
    tagCALLGRAPHNODE *callee; // 0x0c
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char pad_00[0x04];
    tagSYMBOL *sym;     // 0x04
    char pad_08[0x04];
    CallEdge *edges;    // 0x0c
    char pad_10[0xa3];
    unsigned int flags; // 0xb3
};
#pragma pack(pop)

// @ 0x1019d1f0 forced 0,6,1,2,5,7,9/3,4,8; codemotion L7#1 off
void __fastcall WpaBUPropagateAlloca(tagCALLGRAPHNODE *node)
{
    for (CallEdge *e = node->edges; e; e = e->next) {
        tagCALLGRAPHNODE *callee = e->callee;
        if (callee && (callee->flags & 1)) {
            tagSYMBOL *sym = callee->sym;
            if ((sym->flags_3b & 0x8000u) && (sym->flags2 & 0x2000u)) {
                node->flags |= 1u;
                return;
            }
        }
    }
}

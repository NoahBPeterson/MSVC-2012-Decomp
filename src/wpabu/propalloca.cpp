// Propagates the alloca flag from callees to a call-graph node.
#include "callgraph.h"
#include "fesymbol.h"
#pragma pack(push, 1)
#pragma pack(pop)


struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;           // 0x00
    char pad_04[0x08];
    tagCALLGRAPHNODE *callee; // 0x0c
};

#pragma pack(push, 1)
#pragma pack(pop)

// @ 0x1019d1f0 forced 0,6,1,2,5,7,9/3,4,8; codemotion L7#1 off
void __fastcall WpaBUPropagateAlloca(tagCALLGRAPHNODE *node)
{
    for (tagCALLGRAPHEDGE *e = node->edges; e; e = e->next) {
        tagCALLGRAPHNODE *callee = e->callee;
        if (callee && (callee->flags_b3_u & 1)) {
            tagSYMBOL *sym = callee->sym;
            if ((sym->flags_3b & 0x8000u) && (sym->flags2 & 0x2000u)) {
                node->flags_b3_u |= 1u;
                return;
            }
        }
    }
}

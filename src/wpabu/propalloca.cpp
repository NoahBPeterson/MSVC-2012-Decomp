// Propagates the alloca flag from callees to a call-graph node.
#include "callgraphedge.h"
#include "callgraph.h"
#include "fesymbol.h"




// @ 0x1019d1f0 forced 0,6,1,2,5,7,9/3,4,8; codemotion L7#1 off
void __fastcall WpaBUPropagateAlloca(tagCALLGRAPHNODE *node)
{
    for (tagCALLGRAPHEDGE *e = node->callees; e; e = e->nextCallee) {
        tagCALLGRAPHNODE *callee = e->callee;
        if (callee && (callee->flags_b3 & 1)) {
            tagSYMBOL *sym = callee->symbol;
            if ((sym->flags_3b & 0x8000u) && (sym->flags2 & 0x2000u)) {
                node->flags_b3 |= 1u;
                return;
            }
        }
    }
}

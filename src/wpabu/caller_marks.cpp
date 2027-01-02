#include "callgraphnode.h"
#include "callgraphedge.h"
#include "fesymbol.h"
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
void PogoInlineUndoPartialInlinee(tagSYMBOL *);

// @ 0x101a4d70 forced 0,1,2,9,10,11,3,4,7,8/5,6; shrinkwrap off
void WpaBUSetUnoptimizedCaller(tagCALLGRAPHNODE *node)
{
    node->unoptimizedCaller = 1;
    for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->nextCallee) {
        tagCALLGRAPHNODE *callee = edge->callee;
        if (!callee || callee->unoptimizedCaller)
            continue;
        tagSYMBOL *sym = callee->symbol;
        if (!(sym->attributes & 0x8000))
            continue;
        if (callee->flags & 0x100) {
            callee->flags &= ~0x100;
            if (PogoMasterFlag.value == 2)
                PogoInlineUndoPartialInlinee(sym);
        }
        if (sym->flags_5c & 0x2080)
            WpaBUSetUnoptimizedCaller(callee);
    }
}

// @ 0x10199d00 forced 0,2,3,4,9,5,6,8,10,11,1,7
void WpaBUMarkCallerPrecision(tagCALLGRAPHNODE *node, int precision)
{
    if (node->flags_b7 & 0x40000)
        precision |= 2;
    else
        precision |= 1;
    if (precision == node->precision)
        return;
    node->precision = precision;
    for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->nextCallee) {
        tagSYMBOL *sym = edge->callee->symbol;
        // The recursive call passes the current node, not the edge endpoint.
        if ((sym->attributes & 0x8000) && (sym->flags_5c & 0x2000))
            WpaBUMarkCallerPrecision(node, precision);
    }
}

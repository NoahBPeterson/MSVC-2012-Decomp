#include "fesymbol.h"
struct tagCALLGRAPHNODE;
struct CallEdge {
    CallEdge *next;
    char field_4[8];
    tagCALLGRAPHNODE *callee;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    int field_0;
    tagSYMBOL *symbol;
    int field_8;
    CallEdge *callees;
    char field_10[0xa2];
    unsigned char field_b2 : 4;
    unsigned char unoptimizedCaller : 1;
    unsigned char precision : 2;
    char field_b3[4];
    unsigned flags_b7;
    char field_bb[0x41];
    unsigned flags_fc;
};
#pragma pack(pop)
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
void PogoInlineUndoPartialInlinee(tagSYMBOL *);

// @ 0x101a4d70 forced 0,1,2,9,10,11,3,4,7,8/5,6; shrinkwrap off
void WpaBUSetUnoptimizedCaller(tagCALLGRAPHNODE *node)
{
    node->unoptimizedCaller = 1;
    for (CallEdge *edge = node->callees; edge; edge = edge->next) {
        tagCALLGRAPHNODE *callee = edge->callee;
        if (!callee || callee->unoptimizedCaller)
            continue;
        tagSYMBOL *sym = callee->symbol;
        if (!(sym->attributes & 0x8000))
            continue;
        if (callee->flags_fc & 0x100) {
            callee->flags_fc &= ~0x100;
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
    for (CallEdge *edge = node->callees; edge; edge = edge->next) {
        tagSYMBOL *sym = edge->callee->symbol;
        // The recursive call passes the current node, not the edge endpoint.
        if ((sym->attributes & 0x8000) && (sym->flags_5c & 0x2000))
            WpaBUMarkCallerPrecision(node, precision);
    }
}

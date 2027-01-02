// Whether a tuple is dominated by one of a symbol's definitions.
#include "symbol.h"

struct DomNode {
    DomNode *next;                                 // 0
    Tuple *instr;                                  // 4
};

unsigned char __fastcall GoptInstrDominates(Tuple *instr, Tuple *t);

// @ 0x101b1740 forced 0,3,4,6,7/1,2,5
int __fastcall LoptHasDominateDef(Tuple *t, tagSYM *sym)
{
    for (DomNode *p = (DomNode *)sym->defs; p; p = p->next)
        if (GoptInstrDominates(p->instr, t))
            return 1;
    return 0;
}

// Walking a function's tuples backwards, extending the dead ranges of selected opcodes.
#include "tuple.h"
#include "context.h"

struct tagBLOCK {
    char field_0[0x20];
    Tuple *last;                               // +0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;                            // +4
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                       // +8
    char field_c[0x48 - 0xc];
    unsigned lineBase;                         // +0x48
};

void __fastcall LgoGenerateDUChains(tagFUNC *func);
void __fastcall LmdTryDeadExtendOpt(Tuple *t, unsigned size);
void __fastcall LgoFreeDUChains(tagFUNC *func);

// @ 0x1007b820 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,17,18,19,14,16,15,13; conv ?LgoFreeDUChains@@YIXPAUtagFUNC@@@Z dead=0
void __fastcall LgoOptimizeBackward(tagFUNC *func, int)
{
    LgoGenerateDUChains(func);
    for (Tuple *t = func->graph->last->last; t; t = t->prev) {
        if ((t->flags & TUPLE_IS_INSTR) && t->opcode != 0x529 && t->opcode != 0x52a) {
            ((unsigned &)tlsContext.line) = t->line;
            if (t->line)
                ((unsigned &)tlsContext.sourceLine) = t->line + func->lineBase;
            switch (t->opcode) {
            case 0x15b: case 0x160:
                LmdTryDeadExtendOpt(t, 8);
                break;
            case 0x15c: case 0x161:
                LmdTryDeadExtendOpt(t, 0x20);
                break;
            case 0x15d: case 0x162:
                LmdTryDeadExtendOpt(t, 0x10);
                break;
            }
        }
    }
    LgoFreeDUChains(func);
}

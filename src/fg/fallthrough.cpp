#include "tuple.h"

struct tagARC;
struct tagLOOP;
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming, *outgoing;
    tagBLOCK *nextDFO;
    char field_14[8];
    Tuple *marker, *last;
    char field_24[0xac - 0x24];
    tagLOOP *loop;
};
struct tagFLOWGRAPH {
    tagBLOCK *first, *last, *firstDFO;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[0x48 - 0xc];
    unsigned lineBase;
};

tagBLOCK *FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
void FgDeleteArcBlks(tagBLOCK *, tagBLOCK *, tagFUNC *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
tagSYMBOL *newlabel();
Tuple *FgMakeLabelInBlock(tagSYMBOL *, tagBLOCK *);
Tuple *FgMakeGoto(Tuple *, Tuple *);
struct SourceState {
    char field_0[0xdcb0];
    unsigned line;
    char field_dcb4[8];
    unsigned relativeLine;
};
extern __declspec(thread) SourceState tls_0;

// @ 0x101070e0 forced 0,1,2,10,11,12,23,24,3,4,5,18,20,21,22,19,6,7,8,9/13,14,15,16,17; frame align pad; reg _last$1 ecx
tagBLOCK *FgBreakFallThrough(tagBLOCK *from, tagBLOCK *to, Tuple *last, tagFUNC *func)
{
    if (!to || !from->outgoing)
        return 0;
    switch (last->kind) {
    case 0x11:
        if (!last->field_3c) {
            unsigned op = last->opcode;
            if (op != 0x54d) {
                if (op <= 0x5bb)
                    return 0;
                if (op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae)
                    return 0;
                if (op == 0x6af)
                    return 0;
            }
        }
        break;
    case 0x12:
        if (last->field_48 == 0xb98)
            return 0;
        break;
    case 0x13:
        return 0;
    case 0x14:
        if (last->opcode == 0x528)
            return 0;
        break;
    }
    Tuple *label = to->marker->next;
    if (label->opcode != 0x590)
        label = FgMakeLabelInBlock(newlabel(), to);
    tls_0.relativeLine = from->last->prev->line;
    if (from->last->prev->line)
        tls_0.line = from->last->prev->line + func->lineBase;
    Tuple *jump = FgMakeGoto(label, from->last);
    tagBLOCK *split = FgSplitBlock(func, from, jump);
    split->loop = to->loop;
    FgDeleteArcBlks(from, to, func);
    FgAddArc(func, from, split);
    FgAddArc(func, split, to);
    return split;
}

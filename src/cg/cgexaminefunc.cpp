// Counts the instructions of a function for the call graph, leaving out labels, moves that vanish and calls that inlining will replace.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *last;
    char field_8[0x14];
    Tuple *first;
    Tuple *end;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    struct tagFLOWGRAPH *graph;
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char storage;
    char field_35[2];
    Tuple *label;
    unsigned bits;
    char field_3f[0x1d];
    unsigned field_5c;
};
struct tagCALLGRAPHNODE {
    char field_0[0xcf];
    unsigned count;
    unsigned params;
};
#pragma pack(pop)
struct LabelSym {
    char field_0[0x24];
    tagSYMBOL *symbol;
};
static __forceinline bool FallsToLabel(Tuple *t)
{
    if (!Tuple::HasBranchLabel(t))
        return false;
    Tuple *n = t;
    unsigned char kind;
    do {
        n = Tuple::FindNextLabelOrInstr(n);
        if (!n)
            return false;
        kind = n->kind;
    } while (kind == 0x14);
    return kind == 0x1a && ((LabelSym *)t->src)->symbol->label == n;
}
int MscNumFormalParameters(tagSYMBOL *);
unsigned CgInstrCountAfterInlining(unsigned, tagSYMBOL *, unsigned);
// @ 0x10136640 forced 0,1,2,3,4,11,12,13,19,20,26,27,28,29,21,22,23,24,5,6,7,8,9,10,18,16,17,14,15/25; conv ?CgInstrCountAfterInlining@@YIIIPAUtagSYMBOL@@I@Z dead=2; frame align pad
void CgExamineFunc(tagFUNC *func, tagCALLGRAPHNODE *node)
{
    node->params = MscNumFormalParameters(func->symbol) + 1;
    unsigned count = 0;
    Tuple *end = func->graph->last->end;
    for (Tuple *t = func->graph->first->first->next; t != end;) {
        Tuple *next = t->next;
        if (t->flags & 1) {
            unsigned char kind = t->kind;
            if (kind != 0x14) {
                unsigned opcode = t->opcode;
                if (opcode == 0x547) {
                    if (!FallsToLabel(t))
                        count++;
                } else {
                    switch (opcode) {
                    case 0x514:
                    case 0x54d:
                    case 0x54e:
                    case 0x58d:
                        break;
                    case 0x528: {
                        Tuple *n = Tuple::FindNextLabelOrInstr(t);
                        if (n && n->kind == 0x11)
                            break;
                    }
                    default:
                        count++;
                    }
                }
            }
            if (kind == 0xe) {
                tagSYMBOL *callee = Tuple::GetCallFeSym(t);
                if (callee && callee->storage == 4 && (callee->bits & 0x8000) && (callee->field_5c & 0x2000))
                    count = CgInstrCountAfterInlining(count, callee, 0);
            }
        }
        t = next;
    }
    node->count = count;
}

// Merges the code before the jumps to a label that only leads to the function's end.
#include "func.h"
#include "fesymbol.h"
#include "block.h"
#include "tuple.h"
struct tagREGION;
struct tagPROBEINFO { int field_0; int type; };
struct tagARC;
class Tuple;
// Whether the branch keeps its condition with it: a compare-and-branch, or one that is more than a jump.
static __forceinline bool IsCompound(Tuple *t)
{
    if (t->field_3c)
        return true;
    return t->opcode == 0x54d || ((unsigned)t->opcode > 0x5bb && (unsigned)t->opcode < 0x71d
        && t->opcode != 0x627 && t->opcode != 0x63f && t->opcode != 0x6ae && t->opcode != 0x6af);
}
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct tagFGDAGGRAPH;
Tuple *FindNextLabelOrInstr(Tuple *);
int FgTryCommonTailMerge(tagFUNC *, Tuple *);
int FgTryTailMerge(Tuple *, tagFGDAGGRAPH *, tagFGDAGGRAPH *, int *);
// @ 0x101c27c0 forced frame align pad
int FgTryEpilogMerge(tagFUNC *func, Tuple *label, tagFGDAGGRAPH *first, tagFGDAGGRAPH *second, int *again)
{
    if (label->labelSym->refs > 100)
        return 0;
    int changed = 0;
    Tuple *t = label;
    do {
        t = Tuple::FindNextLabelOrInstr(t);
        if (!t || In(t->kind, 0xa0000))
            return 0;
    } while (t->kind != 0xf);
    if (FgTryCommonTailMerge(func, label))
        changed = 1;
    for (Tuple *ref = label->src; ref; ref = ref->next) {
        Tuple *jump = (Tuple *)ref->type.bits;   // here the word at 0x10 is the tuple that refers to the label
        if (jump->kind == 0x11 && !IsCompound(jump) && !(jump->flags & 8) && FgTryTailMerge(jump, first, second, again))
            changed = 1;
    }
    return changed;
}

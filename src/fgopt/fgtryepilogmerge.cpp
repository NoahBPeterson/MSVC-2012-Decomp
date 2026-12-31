// Merges the code before the jumps to a label that only leads to the function's end.
#include "block.h"
struct tagREGION;
struct tagPROBEINFO { int field_0; int type; };
struct tagARC;
class Tuple;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                   // 0x37
    char field_3b[4];
    int refs;                       // 0x3f
    int field_43;
    unsigned short nonBranch : 1;   // 0x47
    unsigned short field_47_1 : 1;
    unsigned short aligned : 1;
    unsigned short field_47_3 : 13;
};
#pragma pack(pop)
struct FlowGraph { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { int field_0[2]; FlowGraph *graph; };
class Tuple {
public:
    void *field_0;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    Tuple *user;                    // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    tagBLOCK *block;                // 0x1c
    int line;
    tagSYMBOL *sym;                 // 0x24
    union { tagPROBEINFO *probe; tagBLOCK *start; };    // 0x28
    tagSYMBOL *labelSym;            // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;
    int field_3c;
    static Tuple *FindNextLabelOrInstr(Tuple *);
    void __thiscall set_region(tagREGION *);
};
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
        Tuple *jump = ref->user;
        if (jump->kind == 0x11 && !IsCompound(jump) && !(jump->flags & 8) && FgTryTailMerge(jump, first, second, again))
            changed = 1;
    }
    return changed;
}

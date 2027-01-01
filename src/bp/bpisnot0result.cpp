// Whether an instruction gives a value that is not 0: 1 for yes, 0 for no and -1 when that is unknown.
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "symbol.h"
#include "accessors.h"
CHECKED_READ(def)
int BpIsNot0Result(Tuple *t);
// @ 0x10222db0 forced conv ?FindProperDefSymBBLimited@Tuple@@SIPAV1@PAV1@PAUtagSYM@@PAPAV1@H@Z dead=2,3
int BpIsNot0Result(Tuple *t)
{
    Tuple *last;
    while (t) {
        if (t->kind == 0xe)
            return 1;
        unsigned opcode = t->opcode;
        if (opcode && opcode < 0x4f5)
            return -1;
        Tuple *leaf;
        switch (opcode) {
        case 0x510:
            leaf = t->src;
            break;
        case 0x52c:
            return 1;
        case 0x532:
            leaf = t->src;
            if (BpIsNot0Result(In(leaf->kind, 6) && Read_def(leaf->sym) ? leaf->sym->def : Tuple::FindProperDefSymBBLimited(t, leaf->sym, &last, 10)))
                return 1;
            leaf = t->src->next;
            break;
        default:
            return 0;
        }
        if (1 << leaf->kind & 6 && Read_def(leaf->sym))
            t = leaf->sym->def;
        else
            t = Tuple::FindProperDefSymBBLimited(t, leaf->sym, &last, 10);
    }
    return 0;
}

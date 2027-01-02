// Find the add/sub tuple that increments a symbol.
#include "tuple.h"
#include "symbol.h"

struct AddSubUse {
    int field_0;
    Tuple *add;                     // +4
};

struct AddSubHead {
    char field_0[0x18];
    Tuple *candidate;               // +0x18
};

struct LeafFields {
    char field_0[0x30];
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
};

// @ 0x10158a40 forced 0,1,2,4,5,6,8,3,7; shrinkwrap off
Tuple *LoptFindIncrementAddSub(tagSYM *sym)
{
    AddSubUse *use = (AddSubUse *)sym->uses_5c;
    if (use->field_0 != 0)
        return 0;
    Tuple *add = use->add;
    if (add->opcode != 0x510)
        return 0;
    Tuple *sub = ((AddSubHead *)add)->candidate;
    if (sub->opcode != 0x52c && sub->opcode != 0x52d)
        return 0;
    if (Tuple::CmpLeafs(((LeafFields *)sub)->dst, ((LeafFields *)add)->src) ||
        Tuple::CmpLeafs(((LeafFields *)add)->dst, ((LeafFields *)sub)->src))
        return 0;
    return sub;
}

// LoptIsIrregularIV: is the symbol an induction variable (some use adds or subtracts to it in the regular shape) that
// also has an increment of another shape: a candidate that is not a subtract, or one whose operands do not match the
// add's?
#include "tuple.h"
#include "symbol.h"

struct AddSubUse {
    AddSubUse *next;                // the list of the symbol's adds and subtracts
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

// @ 0x1015e160 forced 0,1,2,3,5,6,7,13,14,15,16,17,18,9,11,12~,4,8,10~; reg _regular$1 ebx; prio _regular$1 first
int LoptIsIrregularIV(tagSYM *sym)
{
    int irregular = 0, regular = 0;
    for (AddSubUse *use = (AddSubUse *)sym->uses_5c; use; use = use->next) {
        Tuple *add = use->add;
        if (add->opcode == 0x510) {
            Tuple *cand = ((AddSubHead *)add)->candidate;
            if (cand->opcode == 0x52c || cand->opcode == 0x52d) {
                if (Tuple::CmpLeafs(((LeafFields *)cand)->dst, ((LeafFields *)add)->src) ||
                    Tuple::CmpLeafs(((LeafFields *)add)->dst, ((LeafFields *)cand)->src))
                    irregular = 1;
                else
                    regular = 1;
            } else {
                irregular = 1;
            }
        } else if (add->opcode == 0x52c || add->opcode == 0x52d) {
            regular = 1;
        }
        if (regular && irregular)
            break;
    }
    return regular && irregular;
}

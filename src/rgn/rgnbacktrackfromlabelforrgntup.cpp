// Finds an instruction with a known region that can run just before a label.
struct tagSYM;
struct tagBLOCK;
struct tagREGION;
#include "tuple.h"
Tuple *RgnBacktrackFromInstrForRgnTup(Tuple *);
// @ 0x101e4160 exact
Tuple *RgnBacktrackFromLabelForRgnTup(Tuple *label)
{
    Tuple *prev = Tuple::FindPrevInstr(label);
    int falls = prev ? Tuple::HasFallThrough(prev) : 0;
    Tuple *found;
    if (falls) {
        found = RgnBacktrackFromInstrForRgnTup(prev);
        if (found)
            return found;
    }
    for (Tuple *ref = label->src; ref; ref = ref->next) {
        Tuple *branch = (Tuple *)(unsigned long)ref->type;
        if (branch->kind == 0x1d)
            branch = (Tuple *)branch->block_ptr;
        found = RgnBacktrackFromInstrForRgnTup(branch);
        if (found)
            return found;
    }
    return 0;
}

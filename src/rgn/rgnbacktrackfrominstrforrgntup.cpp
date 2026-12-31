// Finds the instruction with a known region that can run just before another one.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagREGION;
struct tagPROBEINFO;
Tuple *RgnBacktrackFromLabelForRgnTup(Tuple *);
// @ 0x101e40f0 exact
Tuple *RgnBacktrackFromInstrForRgnTup(Tuple *t)
{
    if (t->region)
        return t;
    Tuple *prev;
    while ((prev = t->prev) != 0) {
        if (!(prev->flags & 1) && prev->kind != 0x1a)
            continue;
        if (prev->flags & 1 && !Tuple::HasFallThrough(prev))
            return 0;
        if (prev->region)
            return prev;
        if (prev->kind == 0x1a) {
            Tuple *found = RgnBacktrackFromLabelForRgnTup(prev);
            if (found) {
                prev->set_region(found->region);
                return found;
            }
        }
    }
    return 0;
}

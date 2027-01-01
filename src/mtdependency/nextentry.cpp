#include "fesymbol.h"
class MTDependencyGraph {
    static tagSYMBOL *FindNextEntryMarkedForInstantiation(tagSYMBOL *sym);
};

// The next entry, from `sym` on, that is marked for instantiation.
// @ 0x100f29e0 forced 0,3,1,4,2
tagSYMBOL *MTDependencyGraph::FindNextEntryMarkedForInstantiation(tagSYMBOL *sym)
{
    while (sym && !(sym->flags_5c_u8 & 0x20))
        sym = sym->nextEntry;
    return sym;
}

#include <symtab.h>
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
class MTDependencyGraph {
public:
    char field_0[8];
    bool field_8;
};
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
class BottomUpInformation {
public:
    static bool IsReadDeterministic(tagSYMBOL *);
};

// @ 0x1010bde0 forced 0,1,2,3,4,5,7,8,9,10,11,6
bool BottomUpInformation::IsReadDeterministic(tagSYMBOL *sym)
{
    CContext *state = &tlsContext;
    if (!state || !state->tls_6ec ||
        (g_MTDependencyGraph.value->field_8 && (tlsContext.funcSymbol->flags & 0x400000)))
        return true;
    int safe = 0;
    FESYMMAP::MapEntry *entry = (*(FESYMMAP *)tlsContext.symbolMap).buckets[sym->hash & 0x3ff];
    if (entry) {
        do {
            if (entry->sym == sym)
                break;
            entry = entry->next;
        } while (entry);
    }
    if (entry)
        safe = entry->isBottomUpSafe;
    return safe ? true : false; // A direct comparison adds a redundant xor eax, eax.
}

#include "symbol.h"

struct tagSYMWALKDATA {
    tagSYM **slot;
};

// @ 0x100909f0 exact
void SymMarkVisited(tagSYMWALKDATA *walk)
{
    (*walk->slot)->flags_a |= 2;
}

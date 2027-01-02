// Immediate-value hash table of the global-register pass.
#include "tuple.h"
#include "accessors.h"
#include "context.h"

struct tagSYM;
struct tagIMMEDHASH {
    tagIMMEDHASH *next;                             // 0x0
    tagSYM *sym;                                    // 0x4
    char pad_8[0x20];                               // 0x8
};

char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10188e10 exact
tagIMMEDHASH *__fastcall GrgAddToImmedHashTable(tagSYM *sym, unsigned int index)
{
    tagIMMEDHASH *node = (tagIMMEDHASH *)getmem(8, 0x28);
    node->next = tlsContext.immediates[index];
    tlsContext.immediates[index] = node;
    node->sym = sym;
    return node;
}

// The flags at +0x3b are read as an unaligned dword.

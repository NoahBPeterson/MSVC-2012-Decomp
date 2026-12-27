// Interference: the list of symbols whose value is shared (CSE).
#include "context.h"
struct tagSYM;

struct ItfSymNode {
    ItfSymNode *next;               // 0x00
    tagSYM *sym;                    // 0x04
};

char *__fastcall getmem(unsigned kind, unsigned size);

// @ 0x10191780 forced 0,1,3,4,5,2
void __fastcall ItfCSEAddSymValued(tagSYM *sym)
{
    ItfSymNode *node = tlsContext.freeList;
    if (node)
        tlsContext.freeList = node->next;
    else
        node = (ItfSymNode *)getmem(8, 8);
    if (!tlsContext.tls_ecbc)
        tlsContext.tls_ecbc = node;
    node->sym = sym;
    node->next = tlsContext.tls_ecb8;
    tlsContext.tls_ecb8 = node;
}

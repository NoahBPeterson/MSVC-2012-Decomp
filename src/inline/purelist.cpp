// Adding an inlined pure function to the per-thread local list.
#include "context.h"
struct tagSYMBOL;

char *__fastcall getmem(unsigned pool, unsigned size);

struct PureFunctionNode {
    PureFunctionNode *next;
    tagSYMBOL *sym;
};

// @ 0x1019c6a0 exact
void __fastcall InlAddToLocalInlinedPureFunctionList(tagSYMBOL *s)
{
    PureFunctionNode *node = (PureFunctionNode *)getmem(8, 8);
    node->sym = s;
    node->next = (PureFunctionNode *)((void *&)tlsContext.tls_eba4);
    ((void *&)tlsContext.tls_eba4) = node;
}

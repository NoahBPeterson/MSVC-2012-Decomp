// Symbol table operations for SSR (safe region) symbols.
#include "mod.h"

// Return the SSR symbol that matches `sym`, or `sym` itself when there is none.
// @ 0x101d72c0 exact
tagSYMBOL *ModCheckLocalGlobalSsr(tagSYMBOL *sym)
{
    unsigned hash = ModHashName(sym->name);
    tagSYMBOL *found = ModFindL2Ssr(sym, hash, 0);
    return found ? found : sym;
}

// @ 0x101d7240 exact
void ModAddPendingNativeSymsReplacedByManaged(tagSYMBOL *sym)
{
    tagSYMLIST *node = (tagSYMLIST *)getmem(4, 8);
    tagSYMLIST *head = g_103e81a0.value;
    node->symbol = sym;
    node->next = head;
    g_103e81a0.value = node;
}

// @ 0x101d7210 exact
void ModAddNotReadyList(tagSYMBOL *sym)
{
    tagSYMLIST *node = MscListNew<tagSYMLIST>(0x11, &g_103e81ac.value);
    node->symbol = sym;
    node->next = g_103e81b0.value;
    g_103e81b0.value = node;
}

// Unlink `sym` from the list of SSR symbols being replaced.
// @ 0x101d7830 exact
void ModRemoveFromSsrList(tagSYMBOL *sym)
{
    if (sym->module != g_103e81b4.value)
        return;
    tagSYMLIST *p;
    for (p = g_103e81a8.value; p; p = p->next) {
        if (p->symbol == sym)
            break;
    }
    if (p)
        p->symbol = 0;
}

// Replace the SSR symbol stored under `old`'s name by `replacement`.
// @ 0x101d7860 forced 0,2,1,3
void ModReplaceSsrInNameSymtab(tagSYMBOL *old, tagSYMBOL *replacement)
{
    unsigned long hash = ModHashName(replacement->name);
    unsigned bucket = (unsigned)((hash ^ (hash >> 16)) % 0x33d91);
    tagHASHBUCKET *b = L2NameSymtab.buckets[bucket];
    while (true) {
        if (b->symbol == old)
            break;
        b = b->next;
    }
    b->symbol = replacement;
}

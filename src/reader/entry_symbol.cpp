#include "tuple.h"
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
    int flags;
    Tuple *list;
};
extern __declspec(thread) tagTUPSTACK *tls_108e8;

// @ 0x100bdec0 forced 0,1,2,4,6,3/5
Tuple *RdrGetEntrySymbol(tagTUPSTACK **stack)
{
    tagTUPSTACK *s = *stack;
    Tuple *entry = s->head->next;
    if (entry)
        entry->prev = 0;
    *stack = s->next;
    if (s->list)
        Tuple::FreeList(s->list);
    s->head->next = 0;
    s->tail = s->head;
    s->next = tls_108e8;
    tls_108e8 = s;
    unsigned leaf = (1u << entry->kind) & 0xffe;
    __assume(leaf <= 0xffe);
    if (!leaf) {
        Tuple *src = entry->src;
        Tuple::UnlinkSrc(entry, src);
        Tuple::Free(entry->next);
        Tuple::Free(entry);
        entry = src;
    }
    return entry;
}

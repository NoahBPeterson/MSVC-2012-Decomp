// The entry symbol of an inline candidate.
#include "tuple.h"

struct tagSYMBOL;

// @ 0x10095950 forced 0,2,1
tagSYMBOL *__fastcall GetCandidateEntry(Tuple *t)
{
    Tuple *s = t->src;
    if (s->kind == 4)
        return (tagSYMBOL *)s->field_24;
    void *p = *(void **)((char *)s->field_24 + 0xc);
    return (tagSYMBOL *)*(void **)((char *)p + 4);
}

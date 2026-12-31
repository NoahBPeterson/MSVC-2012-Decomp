// Global data-flow: kill the assignments that may reach a symbol.
#include "symbol.h"
#include "context.h"
struct tagBV;
#pragma pack(push, 1)
#pragma pack(pop)

void __fastcall SbvOr(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);

// @ 0x101a55d0 forced 0,1,2,9,3/4,5,6,7,8
void __fastcall GdfKillAssigns(tagSYM *a, tagSYM *b)
{
    tagBV *p = a->assignments;
    if (p) {
        SbvOr(tlsContext.killedInBlock, p);
        SbvOr(tlsContext.tls_dd68, p);
        SbvMinus(tlsContext.availableAtEnd, p);
    }
    tagSYM *head = a->base;
    if (head != b) {
        for (tagSYM *s = head; s; s = s->next) {
            if (s == a)
                continue;
            if (s->offset >= a->size + a->offset)
                continue;
            if (a->offset >= s->size + s->offset)
                continue;
            GdfKillAssigns(s, head);
        }
    }
}

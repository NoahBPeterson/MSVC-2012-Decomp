// build: ltcg
#include "symbol.h"

__declspec(noinline) void __fastcall SymSetAddrTaken(tagSYM *s)
{
    if (s->flags & 2)
        return;
    for (tagSYM *p = s->root; p; p = p->next)
        p->flags |= 2;
}

// @ 0x101c9b00 forced 0,1,2,3,4,6,7,5,8,9,10,11,12,13,14,15; reg _s$1 esi
void __fastcall FlagAsmAliasedVars(Tuple *list)
{
    if (!list)
        return;
    Tuple *t = list;
    do {
        if (t->flags & TUPLE_IS_INSTR) {
            for (Tuple *s = t->src; s; s = s->next) {
                void *sym;
                if (s->kind == 3)
                    sym = (void *)s->field_24;
                else {
                    unsigned char k = s->kind - 5;
                    if (k > 1 || !s->field_2c)
                        continue;
                    sym = (void *)s->field_2c;
                }
                void *def = *(void **)((char *)sym + 0xc);
                if (*(int *)((char *)def + 0x10) == 0)
                    *(unsigned char *)((char *)sym + 9) |= 2;
                else
                    SymSetAddrTaken((tagSYM *)sym);
            }
        }
        t = t->next;
    } while (t);
}

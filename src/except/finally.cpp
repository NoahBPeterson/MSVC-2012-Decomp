// Freeing OP_FINALLYRET entries from the current SEH scope (except.obj).
#include "fleet/tuple_s078.h"
#include "context.h"
struct SehFlags { char pad[0xe8]; unsigned char flags; };
struct Inner { Inner *next; int field_4; };
struct tagSEHINFO { tagSEHINFO *next; int kind; char pad[0x4c]; Inner *field_54; int field_58; };
char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10225b80 exact
void __fastcall SehFreeOPFINALLYRET(Tuple *t)
{
    if (((SehFlags *)tlsContext.func)->flags & 2)
        return;
    tagSEHINFO *p = tlsContext.tries;
    for (;;) {
        if (p->kind == 2 && p->field_58 == (int)t) {
            p->field_58 = 0;
            return;
        }
        p = p->next;
    }
}

// @ 0x10225b30 exact
void __fastcall SehFreeOPFINALLYCALL(Tuple *t)
{
    if (((SehFlags *)tlsContext.func)->flags & 2)
        return;
    tagSEHINFO *o = tlsContext.tries;
    for (;;) {
        if (o->kind == 2) {
            Inner *p = o->field_54;
            while (p) {
                if (p->field_4 == (int)t) {
                    p->field_4 = 0;
                    return;
                }
                p = p->next;
            }
        }
        o = o->next;
    }
}

// @ 0x10225ad0 exact
void __fastcall SehCopyOPFINALLYCALL(Tuple *a, Tuple *b)
{
    if (((SehFlags *)tlsContext.func)->flags & 2)
        return;
    tagSEHINFO *o = tlsContext.tries;
    for (;;) {
        if (o->kind == 2) {
            Inner *p = o->field_54;
            while (p) {
                if (p->field_4 == (int)a) {
                    Inner *n = (Inner *)getmem(0, 8);
                    n->field_4 = (int)b;
                    n->next = p->next;
                    p->next = n;
                    return;
                }
                p = p->next;
            }
        }
        o = o->next;
    }
}

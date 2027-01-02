// Address-mode rewrites: an add becomes an LEA, an LEA becomes an add again.

#include "symbol.h"
#include "tuple.h"

struct tagGOPTLIST;

Tuple *__fastcall GoptWalkList(tagGOPTLIST **cursor);
Tuple *__fastcall LoptGenAddressModeExpression(Tuple *t, Tuple *src);
Tuple *__fastcall LoptFoldToEa(Tuple *other, Tuple *sym);
unsigned long __fastcall MapOpcode(unsigned long op);

// Turn every LEA of the list back into an add of the same operands.
// @ 0x1019fb70 forced 0,3,1,2,4
void __fastcall LoptUndoOplea(tagSYM *sym)
{
    tagGOPTLIST *cursor = sym->list_60;
    for (;;) {
        Tuple *t = GoptWalkList(&cursor);
        if (!t)
            break;
        if (t->opcode == 0x51e) {
            Tuple *ea = LoptGenAddressModeExpression(t, t->src);
            Tuple::ReplaceSrc(t, t->src, ea);
            t->opcode = MapOpcode(0x510);
        }
    }
}

// @ 0x100e82f0 forced 0,1,2,3,4,5,7,8,9,10,11,12,6; shrinkwrap off; counts entry=1000 bi@9.0=0:0:0 fill; speed off
void __fastcall LoptRewriteAddAsLEA(Tuple *t, tagSYM *sym)
{
    if (t->opcode == 0x52c && ((unsigned short)t->type.bits & 0xfff) == 8) {
        Tuple *other = t->src;
        for (Tuple *s = other; s; s = s->next) {
            unsigned mask = (1u << s->kind) & 6;
            __assume(mask <= 6); // Keep the and rather than a byte test.
            if (mask && (tagSYM *)s->field_24 == sym && !(s->flags_1c & 0x80)) {
                if (other == s)
                    other = other->next;
                Tuple *ea = LoptFoldToEa(other, s);
                if (ea) {
                    t->opcode = MapOpcode(0x51e);
                    Tuple::RemoveSrc(t, s);
                    Tuple::ReplaceSrc(t, other, ea);
                }
                return;
            }
        }
    }
}

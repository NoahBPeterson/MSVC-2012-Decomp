// Disambiguation: drop a convert whose operands share a symbol with an earlier definition.
#include "tuple.h"

struct tagSYM {
    char pad_0[0x18];
    Tuple *field_18;                               // 0x18: the tuple that defines the symbol's value
};

unsigned long __fastcall MapOpcode(unsigned long op);

// A local that is returned gives the original's `and eax, 6` where a plain return gives `test al, 6`.
static __forceinline int is_leaf(Tuple *x)
{
    int isRef = (1 << x->kind) & 6;
    if (!isRef)
        return 0;
    return isRef;
}

// @ 0x1008b3c0 open 96% layout: same instructions; the original (profile-laid out) does not shrink-wrap the entry test and places the cold MapOpcode block early; we also fold the first field_18 test into a spilled def
void __fastcall DisamRemoveConvert(Tuple *t)
{
    Tuple *next;
    while (t) {
        next = t->next;
        if (t->opcode == 0x514) {
            Tuple *dst = t->dst;
            if (dst->type.BaseType() != 5) {
                Tuple *src = t->src;
                if (src->type.BaseType() != 5) {
                    if (is_leaf(src) && src->sym->field_18) {
                        if (is_leaf(dst) && dst->sym->field_18) {
                            Tuple *def = src->sym->field_18;
                            for (Tuple *u = t; u; u = u->next) {
                                if (!(u->flags & TUPLE_IS_INSTR))
                                    continue;
                                Tuple *s = u->src;
                                Tuple *nextSrc;
                                for (; s; s = nextSrc) {
                                    nextSrc = s->next;
                                    if (is_leaf(s) && s->sym->field_18 && s->sym == dst->sym) {
                                        Tuple *copy = Tuple::Copy(def->dst, 0);
                                        Tuple::ReplaceSrc(u, s, copy);
                                        Tuple::Unlink(t);
                                    }
                                }
                            }
                        }
                    } else {
                        t->opcode = MapOpcode(0x510);
                    }
                }
            }
        }
        t = next;
    }
}

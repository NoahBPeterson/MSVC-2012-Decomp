// Breaks the single-definition links of a tuple's sources, copying through a temporary where the definition is a call result.
#include "symbol.h"
#include "tuple.h"
#include "context.h"
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
enum tagMEMPOOL { POOL_0 };
struct tagFUNC { char field_0[0xe8]; unsigned flags; };
void ChangeSymDef(tagSYM *, Tuple *);
#include "accessors.h"
CHECKED_READ(def)
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
// @ 0x101c5720 exact
void BreakSrcSDSU(Tuple *t)
{
    Tuple *next;
    for (Tuple *s = t->src; s; s = next) {
        next = s->next;
        if (In(s->kind, 6) && Read_def(s->sym)) {
            Tuple *def = s->sym->def;
            if (def->kind == 0x12) {
                Tuple *tmp = Tuple::MakeTmpVar(s->type);
                if (((unsigned short)tmp->type.bits & 0xfff) >= 0x10) {
                    CContext *state = &tlsContext;
                    __assume(state != 0);
                    state->func->flags |= 8;
                }
                Tuple *move = Tuple::MakeUnary(0x510, s->type, tmp, Tuple::Copy(s, POOL_0), Tuple::InsertAfter, def);
                ChangeSymDef(move->src->sym, def);
                Tuple::ReplaceSrc(t, s, Tuple::Copy(move->dst, POOL_0));
            } else
                Tuple::ChangeSDSUtoSDMU(def);
        }
    }
}

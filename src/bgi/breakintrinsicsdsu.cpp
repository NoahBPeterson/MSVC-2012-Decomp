// Breaks the single-definition links of an intrinsic's sources, moving va_list setup before it, and gives the new insertion point.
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
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "accessors.h"
CHECKED_READ(def)
enum tagMEMPOOL { POOL_0 };
struct tagFUNC { char field_0[0xe8]; unsigned flags; };
int IsVaAList(Tuple *, Tuple *);
unsigned long MapOpcode(unsigned long);
// @ 0x101c5550 exact
Tuple *BreakIntrinsicSDSU(Tuple *t)
{
    Tuple *where = t;
    Tuple *next;
    for (Tuple *s = t->src; s; s = next) {
        next = s->next;
        if (In(s->kind, 6) && Read_def(s->sym)) {
            Tuple *def = s->sym->def;
            if (def->opcode == 0x50d) {
                if (IsVaAList(t, def)) {
                    Tuple::Unlink(def);
                    Tuple::InsertBefore(where, def);
                    where = def;
                } else {
                    def->opcode = MapOpcode(0x510);
                    Tuple::ChangeSDSUtoSDMU(def);
                    if (((unsigned short)s->type.bits & 0xfff) >= 0x10) {
                        CContext *state = &tlsContext;
                        __assume(state != 0);
                        state->func->flags |= 8;
                    }
                    Tuple *value = def->src;
                    if (value->kind != 7)
                        value = def->dst;
                    where = Tuple::MakeTmpUnary(0x50d, s->type, Tuple::Copy(value, POOL_0), Tuple::InsertBefore, where);
                    Tuple::ReplaceSrc(t, s, Tuple::Copy(where->dst, POOL_0));
                }
            }
        }
    }
    return where;
}

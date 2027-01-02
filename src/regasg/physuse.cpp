// Look for where a physical register is still needed.
#include "regasg.h"
#include "context.h"

// @ 0x101e3a70 forced counts entry=0 fill bi@1.0=0:0:0; speed off
int __fastcall RegFindPhysRegUse(Tuple *t, unsigned long reg, Tuple **out)
{
    int count = 0;
    CContext *state = &tlsContext;
    __assume(state != 0);
    tagSYM *sym = state->regmap[reg];
    int cls = sym->field_c_int;
    Tuple *p = t->next;
    while (p->kind != KIND_BLOCK) {
        ++count;
        if (p->flags & TUPLE_IS_INSTR) {
            Tuple *u;
            for (u = p->src; u; u = u->next) {
                if (u->kind == KIND_REG) {
                    tagSYM *s = u->reg;
                    if (s->field_c_int == cls) {
                        if (sym == s)
                            break;
                        if (sym->offset < s->offset + s->offset_24 &&
                            s->offset < sym->offset + sym->offset_24)
                            break;
                    }
                }
            }
            if (u)
                break;
        }
        p = p->next;
    }
    if (p->kind == KIND_BLOCK)
        ++count;
    *out = p;
    return count;
}

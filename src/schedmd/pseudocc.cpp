// Look for a flags use or redefinition between the two instructions.
#include "tuple.h"
#include "sym.h"
#include "context.h"

// Each flags comparison reloads the register table.

static __forceinline tagSYM *FlagsRegister()
{
    return (tagSYM *)(((unsigned char * volatile&)tlsContext.registers) + 0x89e4);
}

// @ 0x100e51c0 forced 0,20,21,1,2,3,4,5,6,7,11,8,9,10,12,16,13,14,15,17,18,19
int __fastcall SchmdPseudoCCDef(Tuple *t, Tuple *next, Tuple *other)
{
    if (t->reg != FlagsRegister() || t->sym != FlagsRegister())
        return 0;

    Tuple *p = next->next;
    if (!p)
        return 0;
    Tuple *end = other->next;
    do {
        if (p == end)
            return 0;
        if (!(p->flags & TUPLE_IS_INSTR) || p->kind == 0x11)
            return 0;
        for (Tuple *e = p->src; e; e = e->next) {
            if (e->kind == KIND_REG) {
                tagSYM *reg = e->reg;
                if (reg->field_c == FlagsRegister())
                    return 0;
            }
        }
        for (Tuple *e = p->dst; e; e = e->next) {
            if (e->kind == KIND_REG && e->reg->field_c == FlagsRegister())
                return 1;
        }
        p = p->next;
    } while (p);
    return 0;
}

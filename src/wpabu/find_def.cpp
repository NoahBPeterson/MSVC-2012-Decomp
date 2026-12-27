#include "tuple.h"
#include "context.h"
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[15];
    Tuple *definition;
    char field_1c[0x1c];
    Tuple *tempDef;
    char field_3c[8];
    unsigned char flags;
};
static __forceinline unsigned HasSymbol(unsigned char kind)
{
    unsigned mask = (1u << kind) & 6;
    __assume(mask <= 6);
    return mask;
}

// @ 0x10101e30 forced 0,1,6,7,14,2,5,10,11,12,13,8,9/3,4; reg operand ebx; spill use
Tuple *WpaBUFindDef(Tuple *use, Tuple *operand)
{
    Tuple *def = 0;
    unsigned char kind = operand->kind;
    if (HasSymbol(kind) && operand->sym->definition) {
        tagSYM *sym = operand->sym;
        CContext *state = &tlsContext;
        __assume(state != 0);
        if (state->tls_115a8) {
            Tuple *dst;
            if (HasSymbol(operand->kind))
                def = Tuple::FindDefSym(use, sym, &dst);
        } else {
            def = sym->definition;
        }
    } else if (HasSymbol(operand->kind)) {
        tagSYM *sym = operand->sym;
        if (sym->kind == 3 && !(sym->flags & 2))
            def = sym->tempDef;
    }
    if (def && def->opcode == 0x510) {
        Tuple *source = WpaBUFindDef(def, def->src);
        if (source)
            def = source;
    }
    return def;
}

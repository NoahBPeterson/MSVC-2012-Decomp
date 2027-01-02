// Says whether a call gets the result of _mballoc as an argument.
#include "tuple.h"
#include "symbol.h"
struct tagSYMBOL;
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
// The source operand, through a reference with an assertion (docs/codegen.md, "Reading fields"). Invented: with it, the
// symbol gets the original's register.
static __forceinline Tuple *SrcOf(Tuple *t)
{
    Tuple *&src = t->src;
    __assume(&src != 0);
    return src;
}
// @ 0x101c6df0 exact
int HasMballocArg(Tuple *t)
{
    for (Tuple *arg = t->src; arg; arg = arg->next) {
        if (!In(arg->kind, 6))
            continue;
        tagSYM *sym = arg->sym;
        if (!*(Tuple *volatile *)&sym->def)
            continue;
        Tuple *def = *(Tuple *volatile *)&sym->def;
        if (def->opcode != 0x524)
            continue;
        Tuple *src = SrcOf(def);
        if (!In(src->kind, 6))
            continue;
        def = Tuple::FindDefSym(def, src->sym, 0);
        if (def && def->opcode == 0x583) {
            src = SrcOf(def);
            if (In(src->kind, 6))
                def = Tuple::FindDefSym(def, src->sym, 0);
        }
        if (def && def->kind == 0x12 && def->intrinNum == 0xdf)
            return 1;
    }
    return 0;
}

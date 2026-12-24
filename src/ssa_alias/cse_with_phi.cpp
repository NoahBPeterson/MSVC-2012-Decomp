// build: ltcg
// What becomes of a use whose reaching definition is a phi.
#include "decls.h"

static __forceinline bool IsUnaliased(Tuple *t)
{
    if (!NoCodeGenPass) {
        if (t->kind == 1)
            return true;
        if (t->kind == 2) {
            tagSYM *sym = t->sym;
            if (!sym->base->field_10 && (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6) &&
                (!(sym->field_9 & 2) || !(sym->field_a & 0x80)))
                return true;
        }
    } else {
        if (t->kind == 1)
            return true;
        if (t->kind == 2 && (t->sym->field_44 & 4))
            return true;
    }
    return false;
}

// Stands in for the one of tupleGetSet, so that the register allocator sees which registers it leaves alone.
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    defNo = value;
}

// @ 0x1008f200 open 94%
void SsaGoptCseWithPhi(tagBLOCK *block, Tuple *instr, Tuple *leaf, tagOPTRENAME *top)
{
    Tuple *def = top->def;
    if (def->ssaKind == 2 && def->ud_link->opcode == 0x529 && !IsUnaliased(leaf)) {
        SsaOptPushDefRename(instr, SSA_CONTEXT_ONE, leaf, top->hash, block);
    } else {
        leaf->set_ssa_DefNo(0);
        leaf->ssaKind = 0;
    }
}

// Another caller: with the zero above alone the link would drop the argument.
void SetDefNo(Tuple *t, unsigned value)
{
    t->set_ssa_DefNo(value);
}

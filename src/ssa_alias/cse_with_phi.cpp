// build: ltcg
// What becomes of a use whose reaching definition is a phi.
#include "decls.h"

// Whether nothing but its own name can touch the operand; gives the operand it read, too.
static __forceinline bool IsUnaliased(Tuple *volatile &operand, Tuple *&t)
{
    if (!NoCodeGenPass) {
        t = operand;
        if (t->kind == 1)
            return true;
        if (t->kind == 2) {
            tagSYM *sym = t->sym;
            if (!sym->base->field_10 && (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6) &&
                (!(sym->field_9 & 2) || !(sym->field_a & 0x80)))
                return true;
        }
    } else {
        t = operand;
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

// @ 0x1008f200 forced 0,17,12,18,19,1,2,3,4,5,16/13,14,15,6,7,8,9,10,11~
void SsaGoptCseWithPhi(tagBLOCK *block, Tuple *instr, Tuple *leaf, tagOPTRENAME *top)
{
    // volatile: the original loads the operand from its stack slot on either path, not once at the start.
    Tuple *volatile &operand = *(Tuple *volatile *)&leaf;
    Tuple *use;
    Tuple *def = top->def;
    if (def->ssaKind == 2 && def->ud_link->opcode == 0x529) {
        if (!IsUnaliased(operand, use)) {
            SsaOptPushDefRename(instr, SSA_CONTEXT_ONE, use, top->hash, block);
            return;
        }
    } else {
        use = operand;
    }
    use->set_ssa_DefNo(0);
    use->ssaKind = 0;
}

// Another caller: with the zero above alone the link would drop the argument.
void SetDefNo(Tuple *t, unsigned value)
{
    t->set_ssa_DefNo(value);
}

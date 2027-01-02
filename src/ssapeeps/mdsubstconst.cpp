// build: ltcg
// CleanSsaMdSubstConst relies on what the whole-program link knows of its callees: Tuple::set_ssa_DefNo leaves ecx alone,
// and MdmCanReplaceImmedWithReg and PpSsaMdSubstWorthIt do not read their last argument. set_ssa_DefNo is the real body
// (tupleGetSet/operands.cpp); the other two are short stand-ins that read what the real ones read first.
#include "context.h"
struct tagBLOCK;
#include "symbol.h"
enum tagMEMPOOL { MEMPOOL_0 };

int CleanSsaProveDef1EqLeaf(unsigned def1, unsigned type, unsigned def2, Tuple *leaf);
void PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *with);

__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    ssaBits = (ssaBits & 3) | (value << 2);
}

__declspec(noinline) int MdmCanReplaceImmedWithReg(Tuple *t, Tuple *imm, tagSYM *)
{
    unsigned op = t->opcode_u32;
    if (op == 0 || op >= 0x4f5 || (imm->flags_1c & 0x80))
        return 0;
    if (op == 0x2c0)
        return t->dst->kind != 1 || t->dst->reg != tlsContext.registers + 5;
    return 1;
}

__declspec(noinline) int PpSsaMdSubstWorthIt(Tuple *t, Tuple *)
{
    return t->dst != 0 && ((1 << t->dst->kind) & 0x66) != 0;
}

// Another caller, so that the link does not fold the constant into the callee.
void SetDefNoElsewhere(Tuple *t, unsigned value)
{
    t->set_ssa_DefNo(value);
}

// @ 0x1013f7e0 forced 0,1,7,8,10,11,2,3,6,4,5,9
int CleanSsaMdSubstConst(Tuple *t, tagBLOCK *, Tuple *src, unsigned *defs)
{
    for (int i = 0; i < 0x21; i++) {
        unsigned def = defs[i];
        if (def == 0xffffffff || def == 0)
            continue;
        unsigned short type = (unsigned short)src->type.bits & 0xfff;
        if (!CleanSsaProveDef1EqLeaf(tlsContext.setOf[def], type, def, src))
            continue;
        Tuple *reg = tlsContext.tls_11cd0[def];
        if (MdmCanReplaceImmedWithReg(t, src, (tagSYM *)reg) && PpSsaMdSubstWorthIt(t, src)) {
            Tuple *copy = Tuple::Copy(reg, MEMPOOL_0);
            copy->ssaBits &= ~3;
            copy->set_ssa_DefNo(0);
            copy->ud_link = reg;
            PpSsaTupReplaceSrc(t, src, copy);
            return 1;
        }
    }
    return 0;
}

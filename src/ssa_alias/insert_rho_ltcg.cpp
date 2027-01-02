// build: ltcg
// SsaOptInsertRho and SsaMarkWeb (ssa_alias.obj). The whole-program link knows that Tuple::set_ssa_DefNo leaves ecx
// alone, so its body (tupleGetSet/operands.cpp, 0x1008f5b0) stands here too.
#include "alias.h"

__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (field_14 & 3) | (value << 2);
}

// Keeps the link from folding value == 0 into set_ssa_DefNo.
void set_ssa_DefNo_elsewhere(Tuple *t, unsigned value)
{
    t->set_ssa_DefNo(value);
}

tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
tagSYM *SsaOptUnaliasedScalarSym(Tuple *leaf);
void SsaLoptRenameInstrUnaliased(Tuple *t, tagBLOCK *block, int flag);

// Read before the assertion, the kind goes through a register.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline Tuple *CopyUnnumbered(Tuple *leaf)
{
    Tuple *copy = Tuple::Copy(leaf, MEMPOOL_NONE);
    copy->link = 0;
    copy->field_14 &= ~3;
    copy->set_ssa_DefNo(0);
    return copy;
}

// @ 0x1008f3e0 forced 0,2,3,4,6,7,8,9,10,11,12,13,14,15,17,16/1,5; frame align on; reg _sym$1 ebx
void SsaOptInsertRho(Tuple *leaf, Tuple *where, tagOPTRENAME *defs, tagBLOCK *block)
{
    tagBV *seen = BvAllocPbv(MEMPOOL_18);
    seen->pool = MEMPOOL_18;
    tagSYM *sym = SsaOptUnaliasedScalarSym(leaf)->owner_sym;
    Tuple *dst;
    if (KindOf(leaf) == 2)
        dst = Tuple::MakeSym(leaf->opcode, sym->type, sym);
    else if (leaf->reg)
        dst = Tuple::MakeReg(leaf->opcode, sym->type, sym, leaf->reg->owner_sym);
    else
        dst = Tuple::MakeReg(leaf->opcode, sym->type, sym, 0);
    Tuple *rho = Tuple::MakeRho(dst->type);
    Tuple::InsertBefore(where, rho);
    rho->blk = block;
    Tuple::AppendDst(rho, dst);
    for (; defs; defs = defs->next) {
        Tuple *copy = CopyUnnumbered(defs->def);
        Tuple::AppendSrc(rho, copy);
        SbvSetBit(seen, SsaOptUnaliasedScalarSym(copy)->number);
        for (tagOPTRENAME *other = defs->associate; other; other = other->associate) {
            tagSYM *otherSym = SsaOptUnaliasedScalarSym(other->def);
            if (SbvTestBit(seen, otherSym->number))
                break;
            Tuple::AppendSrc(rho, CopyUnnumbered(other->def));
            SbvSetBit(seen, otherSym->number);
        }
    }
    if (!SbvTestBit(seen, sym->number))
        Tuple::AppendSrc(rho, CopyUnnumbered(dst));
    SsaLoptRenameInstrUnaliased(rho, rho->blk, 1);
}

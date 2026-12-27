#include "tuple.h"
#include "ip-analysis.h"
#include "context.h"

struct WvmLifetime {
    WvmLifetime *next;
    tagBV *defs;
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    unsigned char flags;
    char field_a[2];
    tagSYM *equiv;
    tagSYM *nextEquiv;
    char field_14[0xc];
    unsigned long bitNumber;
    char field_24[0x14];
    WvmLifetime *lifetimes;
};

unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
tagBV *WvmGetDefLifetime(tagSYM *, unsigned);
void WvmGetRelatedDefs(tagSYM *, tagBV *, Tuple *);

// @ 0x101f69b0 exact
void WvmCheckForLifeDef(Tuple *def, Tuple *instr)
{
    unsigned typeMask = (1u << def->type.BaseType()) & 0x1e;
    __assume(def != 0);
    if (!typeMask)
        return;

    CContext *state = &tlsContext;
    __assume(state != 0);
    tagSYM *sym = def->sym;
    tagSYM *equiv = sym->equiv;
    if (SbvTestBit(state->undefined, equiv->bitNumber) || equiv->nextEquiv || (sym->flags & 2))
        return;
    unsigned char kind = sym->kind;
    if (kind != 3 && kind != 4 && kind != 5 && kind != 6)
        return;
    if (def->operandFlags & 0x100)
        return;

    unsigned ssa = def->field_14;
    if (!(ssa & 3))
        return;
    unsigned defNo = ssa >> 2;
    if (WvmGetDefLifetime(sym, defNo))
        return;

    tagBV *defs = BvAllocPbv((tagMEMPOOL)8);
    defs->pool = 8;
    SbvSetBit(defs, defNo);
    WvmGetRelatedDefs(sym, defs, instr);

    WvmLifetime *life = (WvmLifetime *)getmem(8, sizeof(WvmLifetime));
    life->defs = defs;
    life->next = sym->lifetimes;
    sym->lifetimes = life;
}

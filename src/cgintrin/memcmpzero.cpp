// build: ltcg
// SymSetSyDef leaves edx alone, which its caller here relies on: its body stands in this file.
#include "tuple.h"
struct tagSYM;

struct tagSYM {
    char field_0[0xc];
    tagSYM *root;
    tagSYM *nextEquiv;
    int field_14;
    Tuple *def;
    char field_1c[8];
    long size;
    long offset;
    char field_2c[0x38];
};
typedef void (*Insertion)(Tuple *, Tuple *);


// Records the definition for a symbol and everything that overlaps it. src/sym/setdef.cpp has the function itself.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->def = def;
}

static __forceinline void SymSetDef(tagSYM *sym, Tuple *def)
{
    if (!sym->root->nextEquiv)
        sym->def = def;
    else
        SymSetSyDef(sym, def);
}

// Whether the operand names a symbol: a register or a variable. The mask stays a value, not a test.
static __forceinline int HasSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1024d690 exact
Tuple *CgiMemcmpReturnZero(Tuple *instr)
{
    Tuple *dst = instr->dst;
    TupleType type = dst->type;
    Tuple *t;
    if (HasSymbol(dst) && dst->sym->def) {
        t = Tuple::MakeInstrNoSrc(0x110, type, dst, Tuple::InsertBefore, instr);
        SymSetDef(dst->sym, t);
    } else {
        Tuple *zero = Tuple::MakeTmpInstrNoSrc(0x110, type, Tuple::InsertBefore, instr);
        t = Tuple::MakeUnary(0x13b, type, dst, zero->dst, Tuple::InsertBefore, instr);
    }
    return t;
}

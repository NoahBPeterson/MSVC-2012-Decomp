// build: ltcg
#include "valuehash.h"
#include "context.h"

static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t != 0);
    return t->line;
}
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tlsContext.line = LineOf(t);
    if (LineOf(t))
        tlsContext.sourceLine = LineOf(t) + func->firstLine;
}
void HshMarkAsConvertedFromSDSU(Tuple *t);
// @ 0x101a0020 forced 0,1,2,3,4,8,10,5,6,7,9
void HshFixDst(tagFUNC *func, Tuple *leaf, Tuple *t)
{
    Tuple *dst = t->dst;
    if (KindMask(dst, 6) && dst->sym->definition) {
        tagSYM *base = dst->sym->base;
        Tuple *use;
        Tuple *instr = Tuple::FindUse(t, &use);
        Tuple::ReplaceDst(t, dst, leaf);
        TupleType type = use->type;
        leaf = Tuple::ReplaceSrc(instr, use, leaf);
        if (type.bits != g_103e79d4.bits)
            Tuple::ChangeLeafType(leaf, type);
        SymFree(base);
        HshMarkAsConvertedFromSDSU(leaf);
    } else {
        SetLine(func, t);
        Tuple::MakeUnary(0x510, t->type, dst, leaf, Tuple::InsertAfter, t);
        Tuple::ReplaceDst(t, dst, leaf);
    }
    if (t->flags & 0x80)
        leaf->sym->field_a |= 0x40;
}

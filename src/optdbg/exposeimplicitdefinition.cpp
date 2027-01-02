// Makes the implicit definition of a register visible to the debug info: the destination of a tuple gets the symbol
// tag of the tuple, and its register is narrowed to the alias that holds the symbol.
// A file of its own: the original calls GetNormalizedSym, which is defined with the other generator methods.
#include "tuple.h"
#include "symbol.h"
int __fastcall MscIsTupCopy(Tuple *t, int);
extern const unsigned long RegAttrib[];            // one attribute byte every 4 bytes

// The mask written twice keeps the full-width `and` of the original, without a local that would take a stack slot.
static __forceinline int KindMask(unsigned char kind)
{
    if (!((1 << kind) & 0x1e))
        return 0;
    return (1 << kind) & 0x1e;
}

namespace OptDbg {
class CDbgInfoGenerator {
public:
    static tagSYM *__fastcall GetNormalizedSym(tagSYM *sym);
protected:
    void ExposeImplicitDefinition(Tuple *t);
};

// @ 0x101dbd50 forced conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1; spill _whole$1; slot _number$1$9096 8; slot tv464 -4
void CDbgInfoGenerator::ExposeImplicitDefinition(Tuple *t)
{
    if (!Tuple::GetSymbolTag(t))
        return;
    Tuple *dst = t->dst;
    if (!dst)
        return;
    tagSYM *tag = Tuple::GetSymbolTag(t);
    if (!KindMask(dst->kind) || dst->sym == tag || dst->kind != 1)
        return;
    tagSYM *reg = dst->reg;
    if (!reg || reg->kind != dst->kind || (((const unsigned char *)RegAttrib)[reg->aliases->attrib * 4] & 2))
        return;
    if (tag->kind == 3 && tag->field_18 == 0 && !(dst->sym->kind == 3 && dst->sym->field_18 == 0)) {
        dst->sym = tag;
        return;
    }
    {   // the block ends the life of use, whose slot is free after it
        Tuple *use;
        use = Tuple::FindRegUseBB(t, reg, &use);
        if (use && MscIsTupCopy(use, 0)) {
            Tuple *useDst = use->dst;
            if (KindMask(useDst->kind) && GetNormalizedSym(useDst->sym) == GetNormalizedSym(tag))
                return;
        }
    }
    dst->sym = tag;
    dst = t->dst;
    if (dst->kind != 1)
        return;
    int number = dst->sym->offset_24;
    tagSYM *whole = dst->reg;
    int regNumber = (unsigned short)whole->type & 0xfff;
    if (number == regNumber)
        return;
    for (tagSYM *alias = whole->aliases; alias; alias = alias->nextAlias) {
        if (((unsigned short)alias->type & 0xfff) != number)
            continue;
        if (number > regNumber) {
            if (alias->size_28 <= whole->size_28 && alias->offset_24 + alias->size_28 >= whole->offset_24 + whole->size_28) {
                dst->reg = alias;
                return;
            }
        } else if (alias->size_28 == whole->size_28) {
            dst->reg = alias;
            return;
        }
    }
}
}

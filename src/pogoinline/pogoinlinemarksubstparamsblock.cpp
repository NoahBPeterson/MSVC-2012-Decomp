// Marks the parameters that a block uses and the ones it changes.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "symbol.h"
#include "tuple.h"
#include "bitvector.h"
#include "context.h"
typedef unsigned long BVWORD;
static __forceinline const TupleType &PointerType()
{
    CContext *types = &tlsContext;
    __assume(types != 0);
    return ((TupleType &)types->pointerType);
}
int PogoInlineGetSymParamNumber(Tuple *, tagSYM *, tagSYM *);
int PogoInlineGetParamNumber(Tuple *, Tuple *, tagSYM *);
void SbvSetBit(tagBV *, unsigned long);
// @ 0x10210d60 forced frame align pad
void PogoInlineMarkSubstParamsBlock(tagBLOCK *block, tagSYM *result, Tuple *entry, tagBV *used, tagBV *changed, int hot)
{
    for (Tuple *t = block->first->next; t != block->last; t = t->next) {
        if (!(t->flags & 1))
            continue;
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if ((leaf->kind == 2 || leaf->kind == 3) && leaf->sym->kind == 5) {
                int number = PogoInlineGetSymParamNumber(entry, leaf->sym, result);
                if (hot)
                    SbvSetBit(used, number);
                if (leaf->kind == 3 || (leaf->leafFlags & 0x100) ||
                    !TupleType::EquivType(leaf->type, PointerType()))
                    SbvSetBit(changed, number);
            } else if (leaf->kind == 6 && leaf->src->sym->kind == 5) {
                int number = PogoInlineGetParamNumber(entry, leaf->src, result);
                if (hot)
                    SbvSetBit(used, number);
                if (leaf->leafFlags & 0x100)
                    SbvSetBit(changed, number);
            }
        }
        if (t->opcode == 0x53d)
            continue;
        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next)
            if (leaf->kind == 2 && leaf->sym->kind == 5)
                SbvSetBit(changed, PogoInlineGetParamNumber(entry, leaf, result));
    }
}

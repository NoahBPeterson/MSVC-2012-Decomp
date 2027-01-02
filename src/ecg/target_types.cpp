#include "call_types.h"
template<class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<unsigned long> L2Key;
tagSYMBOL *ModSymLook(unsigned long, tagMOD *);
namespace TypeSystem {
tagRICHTYPE *EnclosingAggregateTypeOfFunction(tagRICHTYPE *);
}
int IsConstructor(tagSYMBOL *);
unsigned char SbvTestBit(tagBV *, unsigned long);

// @ 0x100fccd0 forced 0,2,3,7,9,10,4,5,6,1,8
tagRICHTYPE *ClassOf(tagSYMBOL *sym)
{
    tagRICHTYPE *type = sym->type;
    if (!type)
        return 0;
    // The linkage bit is read as a value: the assume keeps `and eax, 1` before the branch, and the frame the
    // original has (as in OptLiftSrc).
    unsigned external = (sym->flags_3b >> 15) & 1;
    __assume(external <= 1);
    if (external) {
        tagCALLGRAPHNODE *node = sym->node;
        if (!node) {
            unsigned long id = sym->id;
            if (id < L2Key.value) {
                tagSYMBOL *local = ModSymLook(sym->l1Key, sym->module);
                if (local)
                    node = local->node;
            }
        }
        if (node && (node->flags & 8))
            type = node->target->type;
    }
    return TypeSystem::EnclosingAggregateTypeOfFunction(type);
}

// @ 0x100fcc70 forced 0,1,2,3,8,9,4,5,6,7; frame align pad
tagRICHTYPE *ECGIsBaseClassConstructorVftableCandidate(tagSYMBOL *sym, tagBV *excluded)
{
    if ((sym->node->flags & 8) || !sym->type || sym->type->kind != 6 || !IsConstructor(sym))
        return 0;
    tagRICHTYPE *type = ClassOf(sym);
    if (!type->vftable || (excluded && SbvTestBit(excluded, type->id)))
        return 0;
    return type;
}

// @ 0x101a97f0 forced 0,1,3,7,8,9,11,12,2,10,13,14/4,5,6
tagRICHTYPE *ECGGetIndirectCallTargetType(Tuple *call)
{
    Tuple *target = call->src;
    if ((1u << target->kind) & 6) {
        Tuple *def = target->sym->definition;
        if (def)
            target = def->src;
    }
    tagRICHTYPE *type = target->richType;
    if (!type && target->kind == 2) {
        tagSYMBOL *symbol = target->sym->base->symbol;
        if (symbol)
            type = symbol->type;
    }
    if (!type || type->kind != 7 || !type->pointee)
        return 0;
    type = type->pointee;
    while (type->kind == 5)
        type = type->base;
    return type;
}

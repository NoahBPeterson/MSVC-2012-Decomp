// Folding an address computation into the memory references that use it.
#include "peep_types.h"

static __forceinline Tuple *NextUse(Tuple *leaf, tagSYM *sym)
{
    for (leaf = leaf->next; leaf; leaf = leaf->next)
        if (leaf->kind == KIND_REG && leaf->sym == sym)
            break;
    return leaf;
}

// When a register that holds a symbol's address is only used to address memory, name the symbol in those references
// and drop the instruction.
// @ 0x10080760 open 92% other: rewritten from the listing, being refined
int PpAddrFold(Tuple *t)
{
    if (t->opcode != 0x13b && t->opcode != 0x114)
        return 0;
    Tuple *src = t->src;
    if (src->kind != KIND_SYM)
        return 0;
    Tuple *dst = t->dst;
    if (dst->kind != KIND_REG || dst->reg)
        return 0;
    tagSYM *sym = dst->sym;
    if (sym->kind != 3 || sym->base->field_10)
        return 0;
    int uses = sym->uses;
    if (!uses || sym->defs != 1)
        return 0;

    Tuple *parent;
    int left = uses;
    Tuple *use;
    for (use = sym->use; use && left > 0; use = use->prev) {
        if (!(use->flags & 1))
            continue;
        for (Tuple *leaf = Tuple::FindSrcSym(use, sym); leaf; leaf = NextUse(leaf, sym)) {
            left--;
            if (!(leaf->operandFlags & 0x80))
                return 0;
            Tuple *mem = Tuple::FindMemRef(use, leaf, &parent);
            if (mem->kind != KIND_INDIR || mem->opcode != 0x4fe || mem->field_2c || mem->offset < 0)
                return 0;
        }
    }
    if (left > 0)
        return 0;

    tagSYM *target = src->sym;
    for (use = sym->use; uses > 0; use = use->prev) {
        if (!(use->flags & 1))
            continue;
        for (Tuple *leaf = Tuple::FindSrcSym(use, sym); leaf;) {
            uses--;
            Tuple *mem = Tuple::FindMemRef(use, leaf, &parent);
            TupleType type = mem->type;
            tagSYM *part = SymMakeEquiv(target, type, type.bits & 0xfff, mem->offset);
            Tuple *by = Tuple::MakeSym(SymExtractOpcode[target->kind], type, part);
            if (mem->operandFlags & 0x100)
                by->operandFlags |= 0x100;
            leaf = NextUse(leaf, sym);
            if (parent == use->dst)
                Tuple::ReplaceDst(use, mem, by);
            else
                Tuple::ReplaceSrc(use, mem, by);
        }
    }
    Tuple::Remove(t, 0);
    return 1;
}

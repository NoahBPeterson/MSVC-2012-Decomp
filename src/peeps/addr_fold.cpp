// Folding an address computation into the memory references that use it.
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "peep_types.h"

// When a register that holds a symbol's address is only used to address memory, name the symbol in those references
// and drop the instruction.
// @ 0x10080760 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,41,55,42,43,44,46,47,48,49,50,51,52,53,54~,38,39,40,19,18,20,25,26,21,22,23,27,37,28,29,30,31,45,33,34,35,36~,24,32/16,17~; speed off; counts entry=100000 bi@97.0=0:0:0 fill; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg uses eax; reg mem ecx; copyprop L21#1 off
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
    int uses = sym->uses_44;
    if (!uses || sym->field_40 != 1)
        return 0;

    Tuple *parent;
    int left = uses;
    Tuple *user = sym->use;
    Tuple *use = user;
    for (; use && left > 0; use = use->prev) {
        if (!(use->flags & 1))
            continue;
        for (Tuple *leaf = Tuple::FindSrcSym(use, sym); leaf;) {
            left--;
            if (leaf->operandFlags & 0x80) {
                Tuple *mem = Tuple::FindMemRef(use, leaf, &parent);
                if (mem->kind != KIND_INDIR || mem->opcode != 0x4fe || mem->field_2c || mem->offset < 0)
                    return 0;
            } else {
                return 0;
            }
            for (leaf = leaf->next; leaf; leaf = leaf->next)
                if (leaf->kind == KIND_REG && leaf->sym == sym)
                    break;
        }
    }
    if (left > 0)
        return 0;

    tagSYM *target = src->sym;
    for (; uses > 0; user = user->prev) {
        if (!(user->flags & 1))
            continue;
        for (Tuple *leaf = Tuple::FindSrcSym(user, sym); leaf;) {
            uses--;
            Tuple *mem = Tuple::FindMemRef(user, leaf, &parent);
            TupleType type = mem->type;
            tagSYM *part = SymMakeEquiv(target, type, type.bits & 0xfff, mem->offset);
            Tuple *by = Tuple::MakeSym(SymExtractOpcode[target->kind], type, part);
            if (mem->operandFlags & 0x100)
                by->operandFlags |= 0x100;
            Tuple *next = leaf->next;
            if (parent == user->dst)
                Tuple::ReplaceDst(user, mem, by);
            else
                Tuple::ReplaceSrc(user, mem, by);
            for (leaf = next; leaf; leaf = leaf->next)
                if (leaf->kind == KIND_REG && leaf->sym == sym)
                    break;
        }
    }
    Tuple::Remove(t, 0);
    return 1;
}

// Removes the copies in a loop: the operand moves to the instruction that uses the copy.
#include "statements_b163.h"

extern const unsigned long RegAttrib[];
bool VECT_IsAddressInstruction(Tuple *);

static __forceinline bool IsFixedReg(Tuple *leaf)
{
    return leaf->kind == KIND_REG && leaf->reg && leaf->reg->regClass == leaf->kind && (RegAttrib[leaf->reg->number] & 4);
}

// @ 0x10175ab0 forced 0,1,5,6,13,14,7,8,9,10,11,16,2,3,4,17,18,19,28,12,15/20,25,26,33,27,34,21,22,23,29,30,31,32,24; counts entry=1000 bi@21.0=0:0:0 fill; speed off; frame align pad; cse L24#7 off; cse L24#6 off; copyprop L24#46 off
void __fastcall sub_10175ab0(tagFUNC *func, Tuple *loop)
{
    tagBLOCK *end = BlockOf(LoopOf(loop)->exit);
    for (tagBLOCK *stmt = BlockOf(LoopOf(loop)->body); stmt != end; stmt = NextStatement(stmt)) {
        Tuple *first = stmt->first;
        Tuple *prev;
        for (Tuple *t = stmt->last->prev; t != first; t = prev) {
            prev = t->prev;
            if (!(t->flags & TUPLE_IS_INSTR) || VECT_IsAddressInstruction(t) || t->opcode != 0x517)
                continue;
            Tuple *dst = t->dst;
            if (HasDef(dst)) {
                Tuple *leaf;
                Tuple *use = Tuple::FindUse(t, &leaf);
                Tuple *src = t->src;
                Tuple::UnlinkSrc(t, src);
                Tuple::ReplaceAndUnlinkSrc(use, leaf, src);
                Tuple::RemoveEx(t);
            } else {
                Tuple *def = t->src->sym->def;
                Tuple::UnlinkDst(t, dst);
                Tuple::ReplaceAndUnlinkDst(def, def->dst, dst);
                Tuple::RemoveEx(t);
                SetLeafDef(dst, def);
                if ((SymMask(dst) || MemMask(dst)) && !IsFixedReg(dst))
                    dst->prev = def;
            }
        }
    }
}

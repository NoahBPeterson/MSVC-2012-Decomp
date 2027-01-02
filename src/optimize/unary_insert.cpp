// build: ltcg /Ob1
#include "sym.h"

typedef void (*InsertFn)(Tuple *, Tuple *);

// Keep this walk visible so LTCG can leave the leaf in edx for UnlinkSrc.
Tuple *Tuple::FindLeafPrev(Tuple *list, Tuple *leaf)
{
    Tuple *prev = 0;
    for (; list && list != leaf; list = list->next)
        prev = list;
    return prev;
}

// The linked version always constructs a detached instruction.
// @ 0x1004cc90 exact
Tuple *OptTupMakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, InsertFn, Tuple *)
{
    Tuple *placeholder = Tuple::MakeTmpReg(type);
    TupleType t = type;
    Tuple *dst = Tuple::MakeTmpReg(t);
    Tuple *instr = Tuple::MakeUnary(opcode, t, dst, placeholder, 0, 0);
    dst->sym->definition = instr;
    Tuple *old = instr->src;
    Tuple::ReplaceAndUnlinkSrc(instr, old, src);
    Tuple::Free(old);
    *(unsigned char *)&instr->field_24 = 2;
    return instr;
}

static __forceinline void Reinsert(Tuple *parent, Tuple *prev, Tuple *expr)
{
    if (prev)
        Tuple::InsertAfterLeaf(parent, prev, expr);
    else {
        expr->next = parent->src;
        parent->src = expr;
    }
}

// @ 0x1004cbb0 forced 0,1,2,4,5,6,8,3,7
Tuple *OptInsertConvert(Tuple *src, Tuple *parent, TupleType type)
{
    if (src->type.bits == type.bits)
        return src;
    // Both the lookup and the use of prev are conditional on parent.
    Tuple *prev;
    if (parent) {
        prev = Tuple::FindLeafPrev(parent->src, src);
        Tuple::UnlinkSrc(parent, src);
    }
    Tuple *expr = OptTupMakeTmpUnary(0x514, type, src, 0, 0);
    if (parent)
        Reinsert(parent, prev, expr);
    return expr;
}

// The opcode is specialized to 0x516 at the linked call sites.
// @ 0x1004cc20 forced 0,2,3,7,1,4,5,6
Tuple *OptInsertUnary(unsigned long, Tuple *src, Tuple *parent)
{
    Tuple *prev;
    if (parent) {
        prev = Tuple::FindLeafPrev(parent->src, src);
        Tuple::UnlinkSrc(parent, src);
    }
    Tuple *expr = OptTupMakeTmpUnary(0x516, src->type, src, 0, 0);
    if (parent)
        Reinsert(parent, prev, expr);
    return expr;
}

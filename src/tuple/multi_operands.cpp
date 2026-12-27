#include "control_types.h"
#include "context.h"

class MbOpTuple : public OpTuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    MbOpTuple() : OpTuple(13) {}
};
class EaTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_28;
    tagSYM *symbol;
    Tuple *base, *index;
    long displacement;
    unsigned field_3c;
    EaTuple() : Tuple(5) {}
};

// @ 0x100e8640 forced 0,1,3,4,5,7,6,2; frame align pad
Tuple *Tuple::MakeEa(unsigned long op, TupleType type, tagSYM *sym, long displacement,
                     Tuple *base, Tuple *index)
{
    EaTuple *t = new (MP_HEAP) EaTuple;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->symbol = sym;
    t->displacement = displacement;
    if (base) {
        base = UseLeaf(base);
        base->operandFlags |= 0x80;
        t->base = base;
    }
    if (index) {
        index = UseLeaf(index);
        index->operandFlags |= 0x80;
        t->index = index;
    }
    return t;
}

// The linked version uses at most three sources and always inserts before where.
// @ 0x10044d70 forced 0,1,3,4,5,6,7,2
Tuple *Tuple::MakeMultiSrc(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                           Tuple *, Tuple *, Insert, Tuple *where)
{
    OpTuple *t = new (MP_HEAP) OpTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    if (a) {
        Tuple *first = UseLeaf(a);
        t->src = first;
        if (b) {
            Tuple *second = UseLeaf(b);
            first->next = second;
            if (c)
                second->next = UseLeaf(c);
        }
    }
    CompleteInstr(where, t, InsertBefore);
    return t;
}

// @ 0x1016e210 forced 0,1,3,4,5,2
Tuple *Tuple::MakeMbUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src,
                          Tuple *extra, Insert insert, Tuple *where)
{
    MbOpTuple *t = new (MP_HEAP) MbOpTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->dst = UseLeaf(dst);
    t->src = UseLeaf(src);
    if (!(extra->operandFlags & 0x40))
        Free(extra);
    CompleteInstr(where, t, insert);
    return t;
}

static __forceinline bool isPowerOfTwo(unsigned nonzero)
{
    return !(nonzero & (nonzero - 1));
}

// @ 0x1016e170 forced 0,2,3,4,5,6,8,7,1; frame align pad; speed off
Tuple *Tuple::MakeTmpMbUnary(unsigned long op, TupleType type, Tuple *src, Tuple *extra,
                             Insert insert, Tuple *where)
{
    unsigned base = (type.bits >> 12) & 31;
    Tuple *dst;
    if ((base == 6 || base == 7) && type.size() && type.size() <= 8 &&
        isPowerOfTwo(type.size()) && !tlsContext.managed)
        dst = MakeTmpReg(type);
    else
        dst = MakeTmpVar(type);
    Tuple *t = MakeMbUnary(op, type, dst, src, extra, insert, where);
    dst->sym->definition = t;
    return t;
}

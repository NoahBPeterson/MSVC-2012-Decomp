#include "instruction_types.h"
#include "context.h"

// @ 0x1004d7a0 forced 0,1,3/2; frame align pad
Tuple *Tuple::MakeInstr(unsigned long op, TupleType type, Insert insert, Tuple *where)
{
    OpTuple *t = new(MP_HEAP) OpTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->src = t->dst = 0;
    CompleteInstr(where, t, insert);
    return t;
}

// @ 0x1014df50 forced 0,1,3/2
Tuple *Tuple::MakeInstrNoSrc(unsigned long op, TupleType type, Tuple *dst, Insert insert, Tuple *where)
{
    OpTuple *t = new(MP_HEAP) OpTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->dst = UseLeaf(dst);
    CompleteInstr(where, t, insert);
    return t;
}

// @ 0x10102860 forced 0,1,3/2
Tuple *Tuple::MakeUnaryNoDst(unsigned long op, TupleType type, Tuple *src, Insert insert, Tuple *where)
{
    OpTuple *t = new(MP_HEAP) OpTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->dst = 0;
    t->src = UseLeaf(src);
    CompleteInstr(where, t, insert);
    return t;
}

// @ 0x101ac8c0 forced 0,1,3/2; frame align pad
Tuple *Tuple::MakeTernary(unsigned long op, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *c,
                          Insert insert, Tuple *where)
{
    OpTuple *t = new(MP_HEAP) OpTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    t->dst = UseLeaf(dst);
    t->src = UseLeaf(a);
    Tuple *second = UseLeaf(b);
    t->src->next = second;
    t->src->next->next = UseLeaf(c);
    CompleteInstr(where, t, insert);
    return t;
}

// @ 0x10163080 forced 0,1,3/2; frame align pad
Tuple *Tuple::MakeQuestion(unsigned long, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *c,
                           unsigned char predicate, Insert insert, Tuple *where)
{
    QuestionTuple *t = new(MP_HEAP) QuestionTuple;
    t->flags |= 1;
    t->opcode = MapOpcode(0x552);
    t->type = type;
    t->dst = UseLeaf(dst);
    t->src = UseLeaf(a);
    t->src->next = UseLeaf(b);
    t->src->next->next = UseLeaf(c);
    t->predicate = predicate;
    CompleteInstr(where, t, insert);
    return t;
}

extern const unsigned long SymAddressOpcode[];
tagSYM *SymMakeUserVar(tagSYMBOL *);

// @ 0x10048030 forced 0,9,10,11,1,2,3,6,8,7/4,5; frame align pad
Tuple *Tuple::MakeUserAddr(tagSYMBOL *symbol)
{
    switch (symbol->kind) {
    case 1: {
        tagSYM *sym = SymMakeUserVar(symbol);
        return MakeDataAddr(SymAddressOpcode[sym->storage], sym);
    }
    // Keep case 3 separate from the identical fallback to retain the kind test.
    case 3:
        return MakeCodeAddr(0x506, symbol);
    case 4:
        if ((symbol->flags_3b & 0x400) && !(tlsContext.module->flags_398_u8 & 2))
            return MakeDataAddr(0x4fd, SymMakeUserVar(symbol));
        return MakeCodeAddr(0x505, symbol);
    default:
        break;
    }
    return MakeCodeAddr(0x506, symbol);
}

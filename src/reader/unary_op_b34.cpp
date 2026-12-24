// build: ltcg
// The operators of RdrGetTuples' operand stack (reader.obj).
#include "tuple.h"

struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head, *tail;
    int field_c;
    Tuple *list;
    tagTUPSTACK *prelist, *postlist;
};
tagTUPSTACK *RdrNewTupStack();
extern TupleType g_103ea4cc, g_103ea4bc;
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
TupleType type_aryth(TupleType, TupleType);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);

// @ 0x10164be0 forced frame align pad
void RdrUnaryOp(tagTUPSTACK **stack, unsigned long opcode)
{
    TupleType type;
    Tuple *src = RdrTopStackDst(*stack, 0, g_103ea4cc);
    type = type_aryth(src->type, g_103ea4bc);
    RdrAddCvts(&src, type, &(*stack)->tail);
    (*stack)->tail = Tuple::MakeTmpUnary(opcode, src->type, src, Tuple::InsertListAfter, (*stack)->tail);
}

// Stands in for RdrGetTuples, the one caller: it keeps the stack in a local and passes its address, so the link
// knows that RdrUnaryOp's argument slots do not alias *stack and loads it before it stores them.
Tuple *UnaryOpOnLocalStack()
{
    tagTUPSTACK *stack = RdrNewTupStack();
    RdrUnaryOp(&stack, 0x51a);
    RdrUnaryOp(&stack, 0x51b);
    return stack->tail;
}

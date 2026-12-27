// Re-initialise induction variables and register constants inside a loop.
#include "globopt.h"
#include "context.h"

struct tagBLOCK;
struct tagLOOP {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    tagBLOCK *field_10;
    tagBLOCK *header;                           // 0x14
};

Tuple *__fastcall LoptUseOrDefInRange(Tuple *first, Tuple *end, Tuple *probe);
Tuple *__fastcall LoptGenExpression(TupleType type, Tuple *a, Tuple *b, unsigned char c);

// @ 0x101a62d0 exact
Tuple *LoptReInitIV(Tuple *t, tagLOOP *loop)
{
    tagBLOCK *b = loop->field_10;
    Tuple *use = LoptUseOrDefInRange((Tuple *)b->field_1c, b->first, t);
    if (use)
        return use;
    Tuple *expr = tlsContext.initializerPlace;
    TupleType type = t->type;
    Tuple *e = LoptGenExpression(type, t, expr, 0);
    return Tuple::MakeUnary(0x510, type, t, e, Tuple::InsertBefore, tlsContext.initializerPlace);
}

// @ 0x101a6260 forced 0,2,1
void LoptReInitRC(Tuple *t, tagLOOP *loop)
{
    tagBLOCK *b = loop->field_10;
    if (LoptUseOrDefInRange((Tuple *)b->field_1c, b->first, t))
        return;
    Tuple *expr = tlsContext.initializerPlace;
    TupleType type = t->type;
    Tuple *e = LoptGenExpression(type, t, expr, 0);
    Tuple::MakeUnary(0x510, type, t, e, Tuple::InsertBefore, tlsContext.initializerPlace);
}

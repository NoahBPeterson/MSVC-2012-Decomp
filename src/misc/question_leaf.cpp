#include "tuple.h"
#include "context.h"
struct tagSYM {
    unsigned field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    tagSYM *base;
};

// @ 0x10113340 forced 0,5,6,11,12,17,18,7,8,9,10,13,15,16,4,14~,1,2,3; copyprop L5#10 off; copyprop L5#4 off
unsigned char MscUnsafeQuestionArmLeaf(Tuple *t)
{
    if (tlsContext.managed && ((t->flags & 0x80) || t->type.BaseType() == 6 || t->type.BaseType() == 7))
        return 1;
    unsigned char kind = t->kind;
    switch (kind) {
    case 0: case 1: case 2: case 3: case 4:
        if (tlsContext.uninitChecks && (kind == 1 || kind == 2)) {
            tagSYM *sym = t->sym;
            if (sym->base->symbol && sym->kind == 4)
                return 1;
        }
        return (t->operandFlags >> 8) & 1;
    case 5: case 6: {
        unsigned char unsafe = 0;
        // The flag is tested in the second byte, not with a full-width mask.
        if (Tuple::QuerySideEffectHelper(t, 1) || !(((unsigned char *)&t->field_3c)[1] & 1))
            unsafe = 1;
        return unsafe;
    }
    }
    return 0;
}

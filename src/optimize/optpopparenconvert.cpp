// Swaps a conversion with the parenthesis above it when the operand already has single precision.
#include "tuple.h"

struct IntLeaf {
    char field_0[0x28];
    __int64 value;
};
struct SizeWord {
    unsigned short size : 12;
};

struct tagSYM {
    TupleType type;
    char field_4[8];
    tagSYM *equiv;
    tagSYM *nextEquiv;
    int field_14;
    Tuple *definition;
    char field_1c[8];
    unsigned size;
};
extern TupleType g_103e81fc; // single precision

// @ 0x101a86d0 forced 0,3,1,2; reg t201 edx
Tuple *OptPopParenConvert(Tuple *paren)
{
    Tuple *convert = paren->src;
    if (convert->opcode == 0x514 && convert->src->type.bits == g_103e81fc.bits) {
        Tuple *result = paren->dst;
        paren->type.bits = g_103e81fc.bits;
        Tuple *tmp = convert->dst;
        paren->dst = tmp;
        convert->dst = result;
        tmp->sym->definition = paren;
        result->sym->definition = convert;
        tmp->type.bits = g_103e81fc.bits;
        tmp->sym->type.bits = g_103e81fc.bits;
        tmp->sym->size = 4;
        Tuple *operand = convert->src;
        convert->src = tmp;
        paren->src = operand;
        paren = convert;
    }
    return paren;
}

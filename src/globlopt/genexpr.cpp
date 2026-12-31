// Building the address-mode expression of a tuple: a data address or an integer constant, then an add.
#include "symbol.h"
#include "bitvector.h"
#include "tuple.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(sym)

void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

extern const unsigned long SymAddressOpcode[];

#pragma pack(push, 1)
#pragma pack(pop)

// @ 0x1019fe80 forced 0,2,4,7,8,3,1,5,6; frame align pad; reg t222 eax
Tuple *LoptGenAddressModeExpressionCommon(Tuple *a, Tuple *b, TupleType type)
{
    Tuple *data = 0;
    Tuple *offset = 0;
    Tuple *src = (Tuple *)b->field_2c;
    if (src)
        data = Tuple::MakeDataAddr(SymAddressOpcode[(unsigned char)src->opcode], (tagSYM *)src);
    if (b->field_38)
        offset = Tuple::MakeIntConst(type, b->field_38);

    if (data) {
        if (offset) {
            Tuple *sum = Tuple::MakeHshBinary(0x52c, type, data, offset, Tuple::InsertBefore, a);
            data = sum->dst;
            ((tagSYM *)Read_sym(data))->flags_3a |= 2;
            SbvSetBit(tlsContext.inductionVariables, (unsigned long)((tagSYM *)Read_sym(data))->number);
        }
    } else
        data = offset;
    return data;
}

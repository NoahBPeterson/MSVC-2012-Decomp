// Building the address-mode expression of a tuple: a data address or an integer constant, then an add.
#include "tuple.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(sym)

struct tagBV { char pad_0[4]; unsigned char pool_kind; };
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

extern const unsigned long SymAddressOpcode[];

#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x20];
    void *field_20;
    char field_24[0x3a - 0x24];
    unsigned short field_3a;
};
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
            ((tagSYM *)Read_sym(data))->field_3a |= 2;
            SbvSetBit(tlsContext.inductionVariables, (unsigned long)((tagSYM *)Read_sym(data))->field_20);
        }
    } else
        data = offset;
    return data;
}

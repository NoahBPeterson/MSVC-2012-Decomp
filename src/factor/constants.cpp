#include "accessors.h"

CHECKED_READ(value)

CHECKED_READ(kind)

enum tagMEMPOOL { expressionPool = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x14];
    __int64 value;
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static __int64 FixIval(__int64, TupleType);
};
Tuple *FactGetFactor(Tuple *);

// @ 0x1016f0d0 forced 0,2,3,21,4,5,6,8,9,10,12,13,14,17,18,19,15,20,1,11,7,16; reg _left$2 esi
int FactCmpConst(Tuple *a, Tuple *b)
{
    Tuple *x = FactGetFactor(a);
    Tuple *y = FactGetFactor(b);
    if (Read_kind(y) != 7)
        return Read_kind(x) == 7 ? -1 : 0;
    if (Read_kind(x) != 7)
        return 1;
    unsigned __int64 left = Read_value(x) >= 0 ? Read_value(x) : -Read_value(x);
    unsigned __int64 right = Read_value(y) >= 0 ? Read_value(y) : -Read_value(y);
    if (left > right)
        return -1;
    return left != right;
}

// @ 0x1004d580 forced 0,1,11,12,13,14,16,17,20,2,3,4,5,6,18,10,19,15,7,8,9~; reg _x$1 esi; reg _y$1 ecx; reg _b$1 edi; reg _a$1 eax; spill k7; reg t91 eax
Tuple *FactGetCommonFactor(Tuple *a, Tuple *b, unsigned long opcode)
{
    Tuple *x = FactGetFactor(a);
    Tuple *y = FactGetFactor(b);
    if (Read_kind(x) == 7) {
        switch (opcode) {
        case 0x52e: {
            Tuple *factor = Tuple::Copy(y, expressionPool);
            if ((factor->type.bits & 0x1f000) == 0x1000) {
                factor->value = Tuple::FixIval(factor->value >= 0 ? factor->value : -factor->value, factor->type);
            }
            return factor;
        }
        case 0x531: return Tuple::Copy(x, expressionPool);
        case 0x532: return Tuple::Copy(y, expressionPool);
        // The dispatch has an entry of its own for 0x530, whose code is the default's: two copies, which c2 merges.
        case 0x530:
            if (Read_kind(a) == 7)
                return Tuple::Copy(y, expressionPool);
            if (b->kind != 7 && Read_value(y) <= Read_value(x))
                return Tuple::Copy(y, expressionPool);
            break;
        default:
            if (Read_kind(a) == 7)
                return Tuple::Copy(y, expressionPool);
            if (b->kind != 7 && Read_value(y) <= Read_value(x))
                return Tuple::Copy(y, expressionPool);
            break;
        }
    }
    return Tuple::Copy(x, expressionPool);
}

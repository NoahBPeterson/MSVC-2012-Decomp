// Whether the bound of a loop can be worked out in a type without overflow (globlopt.obj).

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
struct tagLOOP;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 3 a symbol's address, 7 an integer constant
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned char field_14[0x28 - 0x14];
    __int64 value;                  // 0x28: an integer constant's value

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void Free(Tuple *t);
};

Tuple *LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);
int OvAddOverflowed(__int64 a, __int64 b, TupleType type);
int OvSubtractOverflowed(__int64 a, __int64 b, TupleType type);
int OvMultiplyOverflowed(__int64 a, __int64 b, TupleType type);

// @ 0x101a8d60 forced 0,1,2,9,10,11,12,13,14,17,6,3,4,5,15,16,19,20,18,7,8/21,22,23,24,25,26,27; counts entry=1000 L5#1=10/990 L5#2=980/10 L9#1=100/880 L10#1=860/20 L10#2=5/15 L10#3=100/775 L10#4=770/5 L12#1=5/865 L12#2=775/90 L12#3=85/5 L14#1=100/0 L19#1=0/100 L21#1=5/95 L21#2=5/90 L21#3=5/85 L21#4=80/5 fill; speed off; frame align pad; reg t313 ecx
unsigned char LoptBoundOk(TupleType type, unsigned long opcode, Tuple *a, Tuple *b, tagLOOP *loop)
{
    a = Tuple::Copy(LoptCalcRegionConstantValue(a, loop), MEMPOOL_DEFAULT);
    b = Tuple::Copy(LoptCalcRegionConstantValue(b, loop), MEMPOOL_DEFAULT);
    unsigned char ok;
    if (!type.IsCompatibleWith(a->type) || !type.IsCompatibleWith(b->type)) {
        ok = 0;
    } else {
        ok = 1;
        if (opcode == 0x52c) {
            if ((a->kind != 7 && a->kind != 3) || (b->kind != 7 && b->kind != 3))
                ok = 0;
            else if (a->kind == 7 && b->kind == 7 && OvAddOverflowed(a->value, b->value, type))
                ok = 0;
        } else if (opcode == 0x52d) {
            if ((a->kind != 7 && a->kind != 3) || (b->kind != 7 && b->kind != 3))
                ok = 0;
            else if (a->kind == 7 && b->kind == 7 && OvSubtractOverflowed(a->value, b->value, type))
                ok = 0;
        } else if (opcode == 0x52e) {
            if (a->kind != 7 || b->kind != 7 || OvAddOverflowed(a->value, 1, type)
                || OvMultiplyOverflowed(b->value, a->value + 1, type))
                ok = 0;
        }
    }
    Tuple::Free(a);
    Tuple::Free(b);
    return ok;
}

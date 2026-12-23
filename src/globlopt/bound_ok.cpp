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

// @ 0x101a8d60 open 98% layout: one jump target is all that is left with `layout:0,1,2,11,19,20,21,22,23,24,26,3,5,8,9,10,4,25,6,7/12,13,14,15,16,17,18`, `frame:align=pad` and `reg:t314=ecx`: the original jumps from the first test of b->kind == 7 in the 0x52c case to the second one, ours past it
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
            if ((a->kind != 7 && a->kind != 3) || (b->kind != 3 && b->kind != 7))
                ok = 0;
            else if (b->kind == 7 && a->kind == 7 && OvAddOverflowed(a->value, b->value, type))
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

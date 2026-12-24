// Whether the constant of a sum or product can be moved to the other side of a comparison (globlopt.obj).
class TupleType {
public:
    unsigned bits;                  // bits 12 to 16: 1 a signed integer, 2 an unsigned one
    TupleType() : bits(0) {}
    // TupleType arguments are copy-constructed into their stack slots.
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c: 3 and 4 an address
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned char field_14[0x28 - 0x14];
    __int64 ival;                   // 0x28
    Tuple *src;                     // 0x30

    static __int64 FixIval(__int64 value, TupleType type);
};

// The conditions 3 to 6 order their operands; the others test for equality.
static __forceinline int IsOrdering(unsigned char condition)
{
    return (unsigned char)(condition - 3) <= 3;
}

// @ 0x101b1760 forced 0,3,4,5,17,8,31,1,7,9,10,11,12,13,18,19,20,29,30/2~,6,14,15,16~,21,22,23,24,25,26,27,28~; order 8 8 < 3
int LoptCompareFoldable(Tuple *t, Tuple *limit, Tuple *constant, unsigned long op, unsigned char condition)
{
    if ((t->type.bits & 0x1f000) == 0x2000 && (t->src->type.bits & 0x1f000) == 0x1000 && IsOrdering(condition))
        return 0;
    switch (op) {
    case 0x52c: {
        if ((1 << limit->kind) & 0x18)
            return 1;
        __int64 a = limit->ival;
        __int64 b = constant->ival;
        __int64 difference = a - b;
        difference = Tuple::FixIval(difference, limit->type);
        if (!IsOrdering(condition))
            return 1;
        // The subtraction may not wrap around.
        if ((limit->type.bits & 0x1f000) == 0x1000) {
            if (b > 0) {
                if (difference < a)
                    return 1;
                return 0;
            }
            if (difference > a)
                return 1;
            return 0;
        }
        if (b > 0) {
            if ((unsigned __int64)difference < (unsigned __int64)a)
                return 1;
            return 0;
        }
        if ((unsigned __int64)difference > (unsigned __int64)a)
            return 1;
        return 0;
    }
    case 0x52e:
        if (limit->ival % constant->ival)
            return IsOrdering(condition);
        return 1;
    }
    return 0;
}

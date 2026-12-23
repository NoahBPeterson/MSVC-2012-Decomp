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

// @ 0x101b1760 open 97% regalloc: this build keeps the 1 of the results in esi and shifts a copy of it for the kind test, where the original makes a 1 in edx; the values of both constants go to other registers and stack slots. With explicit `return 1` and `return 0` the kind test is the original's, but limit and the mask 0x1f000 exchange edi and esi and one value stays in a register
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
        __int64 difference = Tuple::FixIval(a - b, limit->type);
        if (!IsOrdering(condition))
            return 1;
        // The subtraction may not wrap around.
        if ((limit->type.bits & 0x1f000) == 0x1000) {
            if (b > 0)
                return difference < a;
            return difference > a;
        }
        if (b > 0)
            return (unsigned __int64)difference < (unsigned __int64)a;
        return (unsigned __int64)difference > (unsigned __int64)a;
    }
    case 0x52e:
        if (limit->ival % constant->ival)
            return IsOrdering(condition);
        return 1;
    }
    return 0;
}

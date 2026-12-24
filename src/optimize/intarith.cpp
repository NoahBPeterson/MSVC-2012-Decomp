// Integer arithmetic on constants, for the constant folder (optimize.obj). OptConstFold passes an operator tuple, the
// type of its result and its one or two integer constants; the result goes into the first constant, which is then
// converted to that type.
class TupleType {
public:
    unsigned bits;                  // bits 0..11 the size in bytes, 12..16 the base type (1 signed, 2 unsigned)
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +0x04
    unsigned long opcode;           // +0x08
    unsigned char kind;             // +0x0c: 7 for an integer constant
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;        // +0x0f: low 5 bits: a branch's condition code, or a constant's tag
    TupleType type;                 // +0x10
    int field_14;
    int field_18;
    unsigned operandFlags;          // +0x1c
    unsigned short line;
    unsigned short field_22;
    int field_24;
    __int64 ival;                   // +0x28: an integer constant's value
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34

    // The value is read and written through inline accessors. The reads need the getter for the original's code: read
    // directly, `a->ival + b` stored back into a->ival becomes read-modify-write instructions (`add [m], reg`) and
    // the multiply takes its operands the other way round; through the getter each fold computes in registers and
    // stores with an instruction of its own, which the original shares between the folds.
    __int64 get_ival() { return ival; }
    void set_ival(__int64 value) { ival = value; }
};

// Operator opcodes, 17.00 numbering (0x51c and 0x51d named by their place in the older compilers' order).
enum {
    OPARG = 0x50d,
    OPASSIGN = 0x510,
    OPLOAD = 0x512,
    OPCONVERT = 0x514,
    OPNOT = 0x515,
    OPNEG = 0x516,
    OPOVCHECK = 0x51c,
    OPOVCONVERT = 0x51d,
    OPRET = 0x528,
    OPADD = 0x52c,
    OPSUB = 0x52d,
    OPMUL = 0x52e,
    OPMULHI = 0x52f,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
    OPDIV = 0x534,
    OPREM = 0x535,
    OPDIVREM = 0x536,
    OPSHR = 0x537,
    OPRNGCHECK = 0x538,
    OPCMP = 0x53d,
    OPEQ = 0x53e,
    OPSWITCH = 0x550,
    OPINTRINSIC = 0x553,
};

enum { TY_UNSIGNED = 2 };

Tuple *__fastcall const_cvt(Tuple *c, TupleType type, Tuple *t);

// A constant whose tag (the low 5 bits at +0x0f) is 0x1e or 0x1f is not a plain number and is never folded; what
// the two tags stand for is not known.
static inline bool HasTag(Tuple *c, unsigned tag)
{
    return c && (c->condition & 0x1f) == tag;
}

// Folds the operator t over the integer constant a and, for a binary operator, the integer constant b, in 64 bits:
// the result replaces a's value and const_cvt converts a to type. Returns 0 when nothing is folded.
// @ 0x10061980 forced 0,3,4,5,7,8,9,11,2,44,6~,10~,12,15,16,23,24,13,14,1~,21,20,43,19,37,38,26,18,33,34,35,25,27,39,22,17,29,30,31,32,36/28,40,41,42; frame align pad
Tuple *__fastcall OptApplyIntArith(Tuple *t, TupleType type, Tuple *a, Tuple *b)
{
    __int64 bval = 0;
    unsigned base = type.BaseType();
    // Integer and pointer types only, except for a conversion.
    if (!((1 << base) & 0x1e) && t->opcode != OPCONVERT)
        return 0;
    if (HasTag(a, 0x1f) || HasTag(b, 0x1f) || HasTag(a, 0x1e) || HasTag(b, 0x1e))
        return 0;
    if (a->kind != 7)
        return 0;
    if (b) {
        if (b->kind != 7)
            return 0;
        bval = b->get_ival();
    }
    switch (t->opcode) {
    case OPARG:
    case OPASSIGN:
    case OPLOAD:
    case OPOVCHECK:
    case OPOVCONVERT:
    case OPRET:
    case OPMULHI:
    case OPDIVREM:
    case OPCMP:
    case OPEQ:
    case OPSWITCH:
    case OPINTRINSIC:
        return 0;
    case OPNOT:
        a->set_ival(~a->get_ival());
        break;
    case OPNEG:
        a->set_ival(-a->get_ival());
        break;
    case OPADD:
        a->set_ival(a->get_ival() + bval);
        break;
    case OPSUB:
        a->set_ival(a->get_ival() - bval);
        break;
    case OPMUL:
        a->set_ival(a->get_ival() * bval);
        break;
    case OPSHL:
        a->set_ival(a->get_ival() << bval);
        break;
    case OPAND:
        a->set_ival(a->get_ival() & bval);
        break;
    case OPOR:
        a->set_ival(a->get_ival() | bval);
        break;
    case OPXOR:
        a->set_ival(a->get_ival() ^ bval);
        break;
    case OPDIV:
        // Division and remainder by zero are left for the program to raise.
        if (bval == 0)
            return 0;
        if (base == TY_UNSIGNED)
            a->set_ival((unsigned __int64)a->get_ival() / bval);
        else
            a->set_ival(a->get_ival() / bval);
        break;
    case OPREM:
        if (bval == 0)
            return 0;
        if (base == TY_UNSIGNED)
            a->set_ival((unsigned __int64)a->get_ival() % bval);
        else
            a->set_ival(a->get_ival() % bval);
        break;
    case OPSHR:
        if (base == TY_UNSIGNED)
            a->set_ival((unsigned __int64)a->get_ival() >> bval);
        else
            a->set_ival(a->get_ival() >> bval);
        break;
    case OPRNGCHECK:
        // A range check folds to its index when the index is below the limit (a signed compare).
        if (a->get_ival() >= bval)
            return 0;
        break;
    }
    return const_cvt(a, type, t);
}

// Fold a register, symbol or signed displacement into an effective address.
struct tagSYM;
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

#pragma pack(push, 4)
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[0x10];
    tagSYM *sym;
    __int64 ival;
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
};
#pragma pack(pop)

// @ 0x100e8380 forced 0,1,12,13,15,2,3,4,5,6,7,8,9,10,11,14; frame align pad; recalc k0 off; reg k0#1 edx; recalcload k0 off; prio _sym$1 first; reg _a$1 edi; reg k0#2 eax; reg k0#3 eax
Tuple *__fastcall LoptFoldToEa(Tuple *t, Tuple *a)
{
    tagSYM *sym = 0;
    Tuple *base = a;
    unsigned long opcode = 0x4fe;
    union { __int64 wide; long low; } offset;       // only the low half is cleared and passed on
    offset.low = 0;
    switch (t->kind) {
    case 1:
    case 2:
        opcode = 0x4ff;
        base = t;
        break;
    case 3:
        sym = t->sym;
        a = 0;
        break;
    case 7: {
        __int64 value = t->ival;
        // `else return 0`: with the tests the other way round the compiler jumps on the opposite conditions first.
        if (value <= 0x7fffffff)
            ;
        else
            return 0;
        if (value >= -0x80000000i64)
            ;
        else
            return 0;
        offset.wide = value;
        a = 0;
        break;
    }
    default:
        return 0;
    }
    return Tuple::MakeEa(opcode, t->type, sym, offset.low, base, a);
}

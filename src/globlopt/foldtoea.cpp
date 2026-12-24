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

// @ 0x100e8380 open 85% frame: the build keeps the opcode in a register and shares the index clear between the immediate and symbol arms. The original uses separate clears.
Tuple *__fastcall LoptFoldToEa(Tuple *t, Tuple *a)
{
    tagSYM *sym = 0;
    Tuple *base = a;
    volatile unsigned long opcode = 0x4fe;
    __int64 offset = 0;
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
        if (value > 0x7fffffff)
            return 0;
        if (value < -0x80000000i64)
            return 0;
        offset = value;
        a = 0;
        break;
    }
    default:
        return 0;
    }
    return Tuple::MakeEa(opcode, t->type, sym, (long)offset, base, a);
}

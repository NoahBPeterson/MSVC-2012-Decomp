// Expands invlpg: the address goes into a register and the instruction gets a byte operand through it.
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
extern TupleType g_103fa5cc;
Tuple *LoMakeTmpVarReg(TupleType);
// @ 0x1024b150 exact
Tuple *CgiInvlpg(Tuple *t, Tuple **args)
{
    TupleType type = args[0]->type;
    Tuple *address = LoMakeTmpVarReg(type);
    Tuple::MakeUnary(0x13b, type, address, args[0], Tuple::InsertBefore, t);
    return Tuple::MakeUnaryNoDst(0xfd, t->type, Tuple::MakeIndir(0x4fe, g_103fa5cc, 0, 0, address, 0, 1, 0xff), Tuple::InsertBefore, t);
}

// Expands a read of the control and status register through a volatile temporary.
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
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *Volatilize(Tuple *, int);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
extern TupleType g_103fa5c4;
// @ 0x1024a960 exact
Tuple *CgiGetCSR(Tuple *t)
{
    TupleType type = t->type;
    Tuple *value = Tuple::MakeTmpVar(type);
    *(unsigned *)&value->block |= 0x100;
    Tuple *result = Tuple::Volatilize(Tuple::MakeUnary(0x29b, type, value, Tuple::MakePhysReg(0x160, g_103fa5c4), Tuple::InsertBefore, t), 1);
    if (t->dst)
        result = Tuple::Volatilize(Tuple::MakeUnary(0x13b, type, Tuple::UseLeaf(t->dst), value, Tuple::InsertBefore, t), 1);
    return result;
}

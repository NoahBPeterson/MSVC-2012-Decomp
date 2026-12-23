// Expands the write of the FS or GS base into a move to that segment base register.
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
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
extern TupleType g_103fa5c8;
// @ 0x1024ff40 exact
Tuple *CgiWriteFSGSBase(Tuple *t, Tuple **args)
{
    unsigned long opcode;
    unsigned long reg;
    unsigned short number = t->intrinNum;
    if (number > 0x91d) {
        opcode = 0x473;
        reg = 0x4a;
    } else {
        opcode = 0x472;
        reg = 0x49;
    }
    Tuple *base = Tuple::MakePhysReg(reg, g_103fa5c8);
    return Tuple::MakeUnary(opcode, args[0]->type, base, args[0], Tuple::InsertBefore, t);
}

// Expands the read of the FS or GS base into a move from that segment base register.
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
    static Tuple *UnlinkDst(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
extern TupleType g_103fa5c8;
// @ 0x1024e2f0 exact
Tuple *CgiReadFSGSBase(Tuple *t)
{
    unsigned short number = t->intrinNum;
    Tuple *dst = t->dst;
    unsigned long opcode = 0x46f + (number > 0x919);
    if (!dst)
        return t->next;
    Tuple::UnlinkDst(t, dst);
    unsigned long reg = (opcode != 0x46f) + 0x49;
    Tuple *base = Tuple::MakePhysReg(reg, g_103fa5c8);
    return Tuple::MakeUnary(opcode, t->type, dst, base, Tuple::InsertBefore, t);
}

// Expands a debug break into an interrupt 3, or interrupt 0x2c for the other intrinsic.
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
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
extern TupleType g_103fa5c4;
extern TupleType g_103fa608;
// @ 0x102499e0 forced frame align on
Tuple *CgiDebugBreak(Tuple *t)
{
    unsigned short number = t->intrinNum;
    int vector = number != 0x21f ? 0x2c : 3;
    Tuple *trap = Tuple::MakeUnaryNoDst(0xfa, g_103fa5c4, Tuple::MakeIntConst(g_103fa5c4, vector), Tuple::InsertBefore, t);
    Tuple::AppendDst(trap, Tuple::MakePhysReg(0x161, g_103fa608));
    return trap;
}

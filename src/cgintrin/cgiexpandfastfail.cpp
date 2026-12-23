// Expands a fast fail into interrupt 0x29 with the failure code in its register.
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
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
extern TupleType g_103fa5e8;
extern TupleType g_103fa5c4;
extern TupleType g_103fa608;
Tuple *CgiLoadPrecolored(unsigned long, TupleType, Tuple *, Tuple *);
// @ 0x10249ba0 forced frame align on
Tuple *CgiExpandFastFail(Tuple *t, Tuple **args)
{
    Tuple *code = CgiLoadPrecolored(2, g_103fa5e8, args[0], t);
    Tuple *trap = Tuple::MakeUnaryNoDst(0xfa, g_103fa5c4, Tuple::MakeIntConst(g_103fa5c4, 0x29), Tuple::InsertAfter, t);
    Tuple::AppendDst(trap, Tuple::MakePhysReg(0x161, g_103fa608));
    Tuple::AppendSrc(trap, code);
    return trap;
}

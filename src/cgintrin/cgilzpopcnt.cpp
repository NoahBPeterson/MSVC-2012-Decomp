// Expands a leading-zero or population count into its instruction, which also sets the flags.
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
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
extern TupleType g_103fa608;
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *);
// @ 0x1024b290 forced frame align pad
Tuple *CgiLZPopCnt(unsigned long opcode, Tuple *t, Tuple **args, TupleType type)
{
    Tuple *count = Tuple::MakeUnary(opcode, type, t->dst, LoForceOprToType(args[0], type, t), Tuple::InsertBefore, t);
    Tuple::AppendDst(count, Tuple::MakePhysReg(0x161, g_103fa608));
    return count;
}

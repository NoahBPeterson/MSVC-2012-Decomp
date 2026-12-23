// Expands llwpcb: the control block address goes into a temporary, and the instruction reads and writes all memory.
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
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeSymSet(unsigned);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
extern TupleType g_103fa5bc;
extern TupleType g_103fa5ec;
unsigned long LoMOVorLEA(Tuple *);
// @ 0x10249c30 exact
Tuple *CgiExpandLLWPCB(Tuple *t, Tuple **args)
{
    Tuple *load = Tuple::MakeUnary(LoMOVorLEA(args[0]), g_103fa5bc, Tuple::MakeTmpVar(g_103fa5bc), args[0], Tuple::InsertBefore, t);
    Tuple *instr = Tuple::MakeUnaryNoDst(0x46b, g_103fa5ec, load->dst, Tuple::InsertBefore, t);
    Tuple::AppendSrc(instr, Tuple::MakeSymSet(1));
    Tuple::AppendDst(instr, Tuple::MakeSymSet(1));
    return instr;
}

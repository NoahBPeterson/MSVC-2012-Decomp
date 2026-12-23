// Expands a virtual-machine invalidate instruction with a register and a memory operand.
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
    static Tuple *MakeInstr(unsigned long, TupleType, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
};
extern TupleType g_103fa5e8;
Tuple *CgiGenIndirectionResult(Tuple *, TupleType, Tuple *, int);
Tuple *CgiVmInstrGenerateDst(Tuple *, Tuple *);
// @ 0x1024fb80 forced frame align pad
Tuple *CgiVmInv(Tuple *t, Tuple **args, unsigned long opcode)
{
    Tuple *memory = CgiGenIndirectionResult(args[1], g_103fa5e8, t, 0);
    Tuple *instr = Tuple::MakeInstr(opcode, g_103fa5e8, Tuple::InsertAfter, t);
    Tuple::AppendSrc(instr, args[0]);
    Tuple::AppendSrc(instr, memory);
    return CgiVmInstrGenerateDst(t, instr);
}

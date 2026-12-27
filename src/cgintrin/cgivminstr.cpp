// Expands a virtual-machine instruction with one register operand, which reads and writes all memory.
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
    static Tuple *MakeSymSet(unsigned);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
};
extern TupleType g_103fa5e8;
extern TupleType g_103fa5ec;
extern __declspec(thread) int tls_dcf4;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
Tuple *CgiLoadPrecolored(unsigned long, TupleType, Tuple *, Tuple *);
// @ 0x1024f8c0 exact
Tuple *CgiVmInstr(Tuple *t, unsigned long opcode, Tuple **args)
{
    Tuple *operand = CgiLoadPrecolored(1, g_103fa5e8, args[0], t);
    Tuple *instr = Tuple::MakeUnaryNoDst(opcode, g_103fa5ec, operand, Tuple::InsertAfter, t);
    if (tls_dcf4 && !FWvmSafe.value) {
        Tuple::AppendSrc(instr, Tuple::MakeSymSet(1));
        Tuple::AppendDst(instr, Tuple::MakeSymSet(1));
    }
    return instr;
}

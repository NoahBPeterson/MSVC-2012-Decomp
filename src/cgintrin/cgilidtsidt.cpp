// Expands LIDT and SIDT: the descriptor in memory is the source of the one and the result of the other.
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
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
};
extern TupleType g_103fa5e8;
extern __declspec(thread) int tls_dcf4;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
Tuple *CgiGenIndirectionResult(Tuple *, TupleType, Tuple *, int);
// @ 0x1024b430 exact
Tuple *CgiLidtSidt(Tuple *t, unsigned long opcode, Tuple **args)
{
    Tuple *descriptor = CgiGenIndirectionResult(args[0], g_103fa5e8, t, 1);
    Tuple *instr = Tuple::MakeInstr(opcode, g_103fa5e8, Tuple::InsertBefore, t);
    if (opcode == 0x11a)
        Tuple::AppendSrc(instr, descriptor);
    else
        Tuple::AppendDst(instr, descriptor);
    if (tls_dcf4 && !FWvmSafe.value) {
        Tuple::AppendSrc(instr, Tuple::MakeSymSet(1));
        Tuple::AppendDst(instr, Tuple::MakeSymSet(1));
    }
    return instr;
}

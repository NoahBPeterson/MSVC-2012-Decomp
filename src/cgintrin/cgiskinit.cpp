// Expands SKINIT, whose one operand is in a fixed register and which reads and writes all memory.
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
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
};
extern TupleType g_103fa5c4;
extern TupleType g_103fa5ec;
extern TupleType g_103fa608;
extern __declspec(thread) int tls_dcf4;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
Tuple *CgiLoadPrecolored(unsigned long, TupleType, Tuple *, Tuple *);
// @ 0x1024ef00 forced frame align pad
Tuple *CgiSkinit(Tuple *t, Tuple **args)
{
    Tuple *operand = CgiLoadPrecolored(1, g_103fa5c4, args[0], t);
    Tuple *instr = Tuple::MakeUnary(0x221, g_103fa5ec, Tuple::MakePhysReg(0x161, g_103fa608), operand, Tuple::InsertAfter, t);
    if (tls_dcf4 && !FWvmSafe.value) {
        Tuple::AppendSrc(instr, Tuple::MakeSymSet(1));
        Tuple::AppendDst(instr, Tuple::MakeSymSet(1));
    }
    return instr;
}

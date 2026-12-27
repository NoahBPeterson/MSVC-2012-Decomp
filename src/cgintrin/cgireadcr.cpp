// Expands a read of a control register into a move, which also reads the memory the intrinsic names.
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
    static Tuple *MakeSymSet(unsigned);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
extern TupleType g_103fa5e8;
extern __declspec(thread) int tls_dcf4;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
unsigned MscGetSrcPasIndex(Tuple *);
static __forceinline int IsKind(unsigned char kind, int wanted)
{
    return kind == wanted;
}
// @ 0x1024e010 forced 0,2,3,4,5,6,1,7; frame align pad
Tuple *CgiReadCR(unsigned long reg, Tuple *t)
{
    Tuple *dst = t->dst;
    if (!dst)
        return t->next;
    unsigned char kind = dst->kind;
    if (kind == 0xb)
        return t->next;
    Tuple *move = Tuple::MakeUnary(0x158, g_103fa5e8, t->dst, Tuple::MakePhysReg(reg, g_103fa5e8), Tuple::InsertBefore, t);
    if (tls_dcf4 && !FWvmSafe.value)
        Tuple::AppendSrc(move, Tuple::MakeSymSet(MscGetSrcPasIndex(t)));
    return move;
}

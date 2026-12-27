// Expands the thread's TLS base into a load from fs:[0x58], marked as not to be moved unless fibers are generated.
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
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct TLSSTATE {
    char field_0[0xdca0];
    TupleType pointerType;
};
extern __declspec(thread) TLSSTATE tls_0;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> GenFiber;
// @ 0x1024a0e0 exact
Tuple *CgiExpandTLS_Base(Tuple *t)
{
    Tuple *dst = t->dst;
    if (!dst)
        return t->next;
    Tuple *base = Tuple::MakeIndir(0x504, tls_0.pointerType, 0, 0x58, 0, 0, 2, 0xff);
    unsigned flags = (unsigned)base->block & ~0x400 | 0x1800;
    *(unsigned *)&base->block = flags;
    if (!GenFiber.value)
        *(unsigned *)&base->block = flags | 0x200;
    return Tuple::MakeUnary(0x13b, tls_0.pointerType, dst, base, Tuple::InsertBefore, t);
}

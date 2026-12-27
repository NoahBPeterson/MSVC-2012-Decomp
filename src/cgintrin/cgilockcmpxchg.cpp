// Lowers an interlocked compare-exchange intrinsic to a locked cmpxchg on memory, with the comparand in EAX.
#include "accessors.h"
CHECKED_READ(kind)
enum tagMEMPOOL { POOL_0 };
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
    union { tagSYM *sym; unsigned char size; unsigned pasIndex; };
    union {
        __int64 value;
        struct {
            union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
            union { int field_2c; tagSYM *indirect; };
        };
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    unsigned char field_4a;
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeTernary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *Volatilize(Tuple *, int);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
struct MemFlags {
    unsigned scale : 4;
    unsigned : 4;
    unsigned isVolatile : 1;
};
static __forceinline MemFlags &Mem(Tuple *t) { return *(MemFlags *)&t->block; }
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
struct tagSYM { char field_0[0x64]; };
struct tagMOD {
    char field_0[0x398];
    unsigned char field_398;
};
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) tagSYM *tls_113f4;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> NoPrefetch;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
Tuple *LoMakeTmpVarReg(TupleType);
tagSYM *RegGetSubReg(tagSYM *, int, int);
unsigned CgiGetSrcPasIndex(Tuple *);
void CgiAddPrefetchWForLockCmpXchg(Tuple *, Tuple **);
// @ 0x101ac6f0 forced 0,1,2,3,4,5,6,7,8,10/9
Tuple *CgiLockCmpXchg(unsigned long op, Tuple *t, Tuple **srcs, int prefetch)
{
    TupleType type = t->type;
    Tuple *exchange = LoMakeTmpVarReg(type);
    Tuple *comparand = srcs[2];
    Tuple::MakeUnary(0x13b, type, exchange, srcs[1], Tuple::InsertBefore, t);
    Tuple *dest = srcs[0];
    Tuple *address = LoMakeTmpVarReg(dest->type);
    Tuple::MakeUnary(0x13b, dest->type, address, dest, Tuple::InsertBefore, t);
    Tuple *mem = Tuple::MakeIndir(0x4fe, type, 0, 0, address, 0, CgiGetSrcPasIndex(t), 0xff);
    Mem(mem).isVolatile = 1;
    if (!(tls_850->field_398 & 0x20) && prefetch && !NoPrefetch.value && tls_dcf4 && !FWvmSafe.value)
        CgiAddPrefetchWForLockCmpXchg(t, srcs);
    tagSYM *reg = RegGetSubReg(&tls_113f4[1], (type.bits & 0xfff) * 8, 0);
    Tuple *accumulator = LoMakeTmpVarReg(type);
    accumulator->reg = reg;
    Tuple::MakeUnary(0x13b, type, accumulator, comparand, Tuple::InsertBefore, t);
    Tuple *xchg = Tuple::Volatilize(Tuple::MakeTernary(op, type, mem, Tuple::Copy(mem, (tagMEMPOOL)0), exchange, accumulator, Tuple::InsertBefore, t), 0);
    Tuple *dst = t->dst;
    if (!dst || IsKind(Read_kind(dst), 0xb))
        Tuple::AppendDst(xchg, Tuple::MakeReg(0x4fb, type, reg, reg));
    else {
        Tuple *result = LoMakeTmpVarReg(type);
        result->reg = reg;
        Tuple::AppendDst(xchg, result);
        Tuple::MakeUnary(0x13b, type, t->dst, result, Tuple::InsertBefore, t);
    }
    return xchg;
}

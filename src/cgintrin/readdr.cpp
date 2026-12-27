// Expands a read of a debug register into a move from that register.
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
    __int64 value;
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
};
extern TupleType g_103fa5e8;
extern __declspec(thread) int tls_dcf4;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
// The state that starts at offset 8 of the thread block.
struct State { char pad[0xdcec]; int field_dcec; };
extern __declspec(thread) State tls_8;
static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline const __int64 &ValueOf(Tuple *t) { __assume(t != 0); return t->value; }
static __forceinline int Dcf4() { State *s = &tls_8; __assume(s != 0); return s->field_dcec; }
unsigned MscGetSrcPasIndex(Tuple *);
unsigned MscGetDstPasIndex(Tuple *);
void __cdecl error(int, ...);

// @ 0x1024e0a0 forced cse L6#2 off; cse L5#3 off; copyprop L5#14 off; frame align pad; reg s396 esi; reg t302 edx; reg t305 eax
Tuple *CgiReadDR(Tuple *t, Tuple **args)
{
    unsigned long reg = 0x58; // DR0
    __int64 low = 0;
    Tuple *index = args[0];
    if (KindOf(index) == 7 && ValueOf(index) >= low && ValueOf(index) < 8) {
        __int64 number = ValueOf(index);
        reg += (unsigned long)number;
    } else
        error(0x349);
    Tuple *dst = t->dst;
    Tuple *result;
    Tuple *to = dst;
    if (Dcf4() && !FWvmSafe.value) {
        if (dst->kind == 0xb)
            to = Tuple::MakeTmpVar(g_103fa5e8);
        unsigned srcPas = MscGetSrcPasIndex(t);
        unsigned dstPas = MscGetDstPasIndex(t);
        result = Tuple::MakeUnary(0x158, g_103fa5e8, to, Tuple::MakePhysReg(reg, g_103fa5e8), Tuple::InsertBefore, t);
        Tuple::AppendSrc(result, Tuple::MakeSymSet(srcPas));
        Tuple::AppendDst(result, Tuple::MakeSymSet(dstPas));
    } else {
        if (!dst)
            dst = Tuple::MakeTmpVar(g_103fa5e8);
        result = Tuple::MakeUnary(0x158, g_103fa5e8, dst, Tuple::MakePhysReg(reg, g_103fa5e8), Tuple::InsertBefore, t);
    }
    return result;
}

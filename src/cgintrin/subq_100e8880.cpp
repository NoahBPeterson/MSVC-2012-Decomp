// Expands setjmp: puts the frame and the buffer into the argument registers and calls the library function.
#include "accessors.h"

class TupleType {
public:
    unsigned bits;                  // bits 0..11: the size
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Size() const { return bits & 0xfff; }
};
struct tagSYM {
    char field_0[0x64];
};
struct tagSYMBOL;
struct tagFUNC {
    char field_0[0xe4];
    unsigned flags_e4;
    unsigned flags_e8;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;             // 0xb: a symbol set
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    int line;
    union { tagSYM *sym; unsigned pasIndex; };
    tagSYM *reg;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    char field_38[9];
    unsigned char flags_41;

    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *reg);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, void (*)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUserAddr(tagSYMBOL *);
};
extern TupleType g_103fa5bc;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// The state of the thread that starts at offset 8.
struct ThreadState {
    char field_0[0x113ec];
    tagSYM *registers;                              // tls_113f4
};
extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) tagSYM *tls_113f4;        // ThreadState::registers
extern __declspec(thread) tagFUNC *tls_dccc;        // the function being compiled
extern __declspec(thread) int tls_dcf4;

tagSYM *RegGetSubReg(tagSYM *, int bits, int offset);
tagSYM *SymMakeTmpVar(TupleType);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned long LoMOVorLEA(Tuple *);
Tuple *LoMakeCall(unsigned long, TupleType, Tuple *dst, Tuple *address, unsigned char convention,
                  void (*)(Tuple *, Tuple *), Tuple *where);
void LoAddCallSrcDst(Tuple *);

// Whether a leaf names a symbol; the mask stays in a local, as c2 keeps the `and`.
static __forceinline int NamesSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline tagSYM *Registers()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state->registers;
}

// @ 0x100e8880 forced 0,1,2,3,4,5,7,15,8,9,12,13,10,11,14,6; conv ?LoMakeCall@@YIPAVTuple@@KVTupleType@@PAV1@1EP6IX11@Z1@Z dead=0,4,5; conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align; frame align pad; reg t551#3 ecx
Tuple *CgiSetjmp(tagSYMBOL *function, Tuple *t, Tuple **args)
{
    Tuple *result = t->dst;
    Tuple *dst = result;
    if (result && NamesSymbol(result)) {
        TupleType type = result->type;
        result = LoMakeTmpVarReg(type);
        result->reg = RegGetSubReg(&Registers()[1], type.Size() * 8, 0);
        Tuple::MakeUnary(0x13b, type, dst, result, Tuple::InsertAfter, t);
    }
    Tuple *buffer = Tuple::MakeReg(0x4fb, g_103fa5bc, SymMakeTmpVar(g_103fa5bc), &tls_113f4[2]);
    Tuple::MakeUnary(LoMOVorLEA(args[0]), g_103fa5bc, buffer, args[0], Tuple::InsertBefore, t);
    Tuple *frame = Tuple::MakeReg(0x4fb, g_103fa5bc, SymMakeTmpVar(g_103fa5bc), &tls_113f4[3]);
    unsigned long base = (tls_dccc->flags_e4 & 0x1000) || (tls_dccc->flags_e8 & 0x100) ? 6 : 5;
    Tuple::MakeUnary(0x13b, g_103fa5bc, frame, Tuple::MakePhysReg(base, g_103fa5bc), Tuple::InsertBefore, t);
    Tuple *call = LoMakeCall(0, t->type, result, Tuple::MakeUserAddr(function), 0, Tuple::InsertBefore, t);
    call->flags_41 |= 0x10;
    Tuple::AppendSrc(call, buffer);
    Tuple::AppendSrc(call, frame);
    LoAddCallSrcDst(call);
    if (tls_dcf4 && !FWvmSafe.value) {
        for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
            if (leaf->kind == 0xb) {
                Tuple::AppendDst(call, Tuple::MakeSymSet(leaf->pasIndex));
                break;
            }
        }
    }
    return call;
}

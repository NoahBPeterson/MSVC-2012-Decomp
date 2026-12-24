// build: ltcg /Ob1 /GS
// MSIL calls: from the metadata's call-site signature to a call tuple with its arguments.
#include <string.h>
#pragma function(memset)

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
enum { TYBT_STRUCT = 6, TYBT_BLOCK = 7, TYBT_GCREF = 0xc };
struct tagCILMETASCOPE;
struct tagCORSIG;
struct tagFUNC;
class Tuple;
typedef void (*InsertFn)(Tuple *, Tuple *);

class TupleType {
public:
    unsigned bits;                                    // bits 0..11: the size, bits 12..16: the base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned Base() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    // A value that is moved as a block of Size() bytes.
    __forceinline bool IsBlock() const { return Base() == TYBT_STRUCT || Base() == TYBT_BLOCK; }
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x4d];
    unsigned long token;                              // of a call-site signature
};
#pragma pack(pop)
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    char field_8[2];
    unsigned char gcFlags;
    char field_b[0xd];
    Tuple *definer;                                   // the instruction that sets a temporary
};
struct tagCALLSIGNATURETYPE {
    TupleType type;
    unsigned size;
    tagCALLSIGNATURETYPE();
    __forceinline tagCALLSIGNATURETYPE(TupleType t, unsigned n) : type(t), size(n) {}
};
struct tagCALLSIGNATURE;
class Tuple {
public:
    virtual ~Tuple() {}
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    union {
        Tuple *link;                                  // on the reader's stack, the entry below
        unsigned long token;                          // of a method operand
    };
    unsigned field_1c : 6;
    unsigned mustCopy : 1;                            // the tuple is still used elsewhere
    unsigned field_1c_7 : 25;
    int field_20;
    tagSYM *sym;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *InsertSrc2(Tuple *, Tuple *);
    static void Free(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, InsertFn, Tuple *);
    static tagCALLSIGNATURE *EnterCallSignature(unsigned char, int, tagCALLSIGNATURETYPE, tagCALLSIGNATURETYPE *);
    void set_isGcPtrRef(unsigned char);
};
// What a lowered call knows of the function it calls.
struct CallDescriptor {
    CallDescriptor *next;
    tagCALLSIGNATURE *signature;
    tagSYMBOL *callee;
    int field_c;
};
class CallTuple : public Tuple {
public:
    char field_38[4];
    union {
        tagSYMBOL *callee;
        CallDescriptor *descriptor;                   // of a lowered call
    };
    char field_40;
    unsigned char field_41;
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> WvmIndirCallSymbol;
extern TupleType g_103fa17c, g_103fa180, g_103fa184;
extern const unsigned short g_1003be00[];
__declspec(noreturn) void assert(const unsigned short *, int);

// What the functions here read in the thread's block, seen from the state that starts at +8 there.
struct ThreadState {
    char field_0[0xdc98];
    TupleType objectType;                             // the type of an object reference
};
__declspec(thread) unsigned char tls_0[0xdcc0];
static __forceinline ThreadState *GetThreadState()
{
    ThreadState *state = (ThreadState *)(tls_0 + 8);
    __assume(state != 0);                             // keeps the add of 8 apart from the offset
    return state;
}

char *getmem(unsigned, unsigned);
TupleType p2type(unsigned base, unsigned long size, unsigned short, unsigned short);
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYMBOL *WvmHashLookupToken(unsigned long);
void IMetaGetCallSiteInfo(tagCILMETASCOPE *, unsigned long, unsigned *convention, unsigned *base, unsigned *size, int *count,
                          int *hasThis, unsigned **const bases, unsigned **const sizes, tagCORSIG ***const, int pool, int *);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
Tuple *MSILUntangleExprs(Tuple *, Tuple *);
void MSILSetCorMethodType(Tuple *, int);

// Another array of objects in the link: ??_H then keeps its count, size and constructor arguments.
struct Counted { int value[3]; Counted(); };
void UseCounted(Counted *);
void FillCounted()
{
    Counted list[7];
    UseCounted(list);
}
// It reads neither of its last arguments, and the link does not pass them.
__declspec(noinline) TupleType p2type(unsigned base, unsigned long size, unsigned short, unsigned short)
{
    TupleType t;
    t.bits = base << 12 | size;
    return t;
}
enum { MAX_ARGUMENTS = 0x401 };

// @ 0x101ff160 open 92% other: the call of EnterCallSignature: the original pushes the by-value type before args (as in 0x100edc10, 0x100edd00 and 0x100eb110); not tied to the struct's alignment, /O2, a body of the callee in this file, or doubles in it. Besides that only 8 more bytes of frame, which hold the array 8-aligned, and ebx and edi exchanged
// The array constructor ??_H stays a call at this depth; what is __forceinline is still inlined.
#pragma inline_depth(0)
Tuple *MSILLoweredCall(unsigned long opcode, tagCILMETASCOPE *scope, Tuple *callee, Tuple *where, tagFUNC *)
{
    int isIndirect = opcode == 0x61c;
    tagCALLSIGNATURETYPE arguments[MAX_ARGUMENTS];
    unsigned long token;
    Tuple *site;
    if (!isIndirect) {
        token = callee->token;
    } else {
        site = callee;
        token = site->sym->symbol->token;
        callee = Tuple::MakeIndir(0x4fe, GetThreadState()->objectType, SymMakeUserVar(WvmIndirCallSymbol.value), 0, 0, 0, 6,
                                  0xff);
    }
    unsigned convention, base, size;
    int count, hasThis;
    unsigned *bases, *sizes;
    IMetaGetCallSiteInfo(scope, token, &convention, &base, &size, &count, &hasThis, &bases, &sizes, 0, 8, 0);
    TupleType type;
    if (opcode == 0x68e) {
        type = g_103fa17c;
        --count;
    } else if (base != TYBT_BLOCK) {
        type = p2type(base, size, 0, 0);
    } else {
        type = g_103fa180;
    }
    if (count > MAX_ARGUMENTS)
        assert(g_1003be00, 0x190);
    CallTuple *call = (CallTuple *)Tuple::MakeCall(opcode, type, 0, callee, convention, Tuple::InsertBefore, where);
    memset(arguments, 0, count * sizeof(arguments[0]));
    tagCALLSIGNATURE *signature = Tuple::EnterCallSignature(convention, count, tagCALLSIGNATURETYPE(type, size), arguments);
    CallDescriptor *descriptor = (CallDescriptor *)getmem(0, sizeof(CallDescriptor));
    descriptor->next = 0;
    descriptor->signature = signature;
    call->descriptor = descriptor;
    if (isIndirect) {
        descriptor->callee = site->sym->symbol;
        if (!site->mustCopy)
            Tuple::Free(site);
    } else {
        descriptor->callee = WvmHashLookupToken(token);
    }
    return call;
}


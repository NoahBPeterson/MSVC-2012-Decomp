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
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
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
    tagCALLSIGNATURETYPE(TupleType t, unsigned n) : type(t), size(n) {}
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

// Kept as a call: it leaves ecx alone, and the callers rely on that.
__declspec(noinline) void Tuple::set_isGcPtrRef(unsigned char value)
{
    flags = (unsigned char)((flags & 0x7f) | (value << 7));
}
// MSILLoweredUnary (0x101ff4a0, helpers.cpp) passes a flag it was given, so the link keeps the argument.
void MarkResult(Tuple *t, int gc)
{
    t->set_isGcPtrRef((unsigned char)gc);
}

// @ 0x101fbe50 forced conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; frame align pad
Tuple *MSILCall(tagCILMETASCOPE *scope, Tuple *top, Tuple *callee, Tuple *where, int isIndirect, int isVirtual, int isNew,
                tagFUNC *, int methodType)
{
    Tuple *argument;
    Tuple *last;
    Tuple *site;
    unsigned long token;
    if (!isIndirect) {
        token = callee->token;
    } else {
        site = callee;
        callee = top;
        top = top->link;
        token = site->sym->symbol->token;
    }
    unsigned convention, base, size;
    int count, hasThis;
    unsigned *bases, *sizes;
    IMetaGetCallSiteInfo(scope, token, &convention, &base, &size, &count, &hasThis, &bases, &sizes, 0, 8, 0);
    TupleType type;
    Tuple *result;
    if (base != TYBT_BLOCK) {
        type = p2type(base, size, 0, 0);
        result = Tuple::MakeTmpReg(type);
        if (base == TYBT_GCREF) {
            result->set_isGcPtrRef(1);
            result->sym->gcFlags |= 0x40;
        }
    } else {
        type = g_103fa180;
        result = 0;
    }
    CallTuple *call = (CallTuple *)Tuple::MakeCall(0x545, type, result, callee, convention, Tuple::InsertBefore, where);
    if (isVirtual)
        call->field_41 |= 4;
    where = call;
    for (int i = count - 1; i >= isNew; --i) {
        argument = top;
        if (bases[i] == TYBT_STRUCT) {
            if (!sizes[i])
                sizes[i] = top->type.Size();
            sizes[i] = (sizes[i] + 3) & ~3;
        }
        if (!(convention & 0x40))
            type = p2type(bases[i], sizes[i], 0, 0);
        else
            type = top->type;
        top = top->link;
        Tuple *copy;
        if (!type.IsBlock()) {
            if (type.bits != argument->type.bits) {
                last = where->link;
                RdrAddCvts(&argument, type, &last);
            }
            copy = Tuple::MakeTmpUnary(0x50d, type, argument, Tuple::InsertBefore, where);
        } else {
            copy = Tuple::MakeTmpMbUnary(0x524, type, argument, Tuple::MakeIntConst(g_103fa184, sizes[i]),
                                         Tuple::InsertBefore, where);
        }
        if (bases[i] == TYBT_GCREF) {
            copy->dst->set_isGcPtrRef(1);
            copy->dst->sym->gcFlags |= 0x40;
        }
        argument = Tuple::Copy(copy->dst, MEMPOOL_DEFAULT);
        argument->mustCopy = 1;
        Tuple::InsertSrc2(call, argument);
        if ((convention & 0x1c) == 0xc)
            where = copy;
    }
    if (isIndirect) {
        call->callee = site->sym->symbol;
        Tuple::Free(site);
    } else if (convention & 0x40) {
        call->callee = WvmHashLookupToken(token);
    }
    if (result) {
        result->sym->definer = call;
        Tuple *copy = Tuple::Copy(result, MEMPOOL_DEFAULT);
        copy->link = top;
        top = copy;
    } else if (!isNew) {
        top = MSILUntangleExprs(top, call);
    }
    MSILSetCorMethodType(call, methodType);
    return top;
}

// build: /GS
// Three functions of reader.obj, wpabu.obj and wpautl.obj together. Each part
// declares the shared records as its own object file sees them.
#include "real_constant.h"

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type, 0..11: the size
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct tagSYM;
struct tagFUNC;
struct tagTUPSTACK;

class Tuple {
public:
    void *vtable;                                   // +0
    Tuple *next;                                    // +4
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    TupleType type;                                 // +0x10
    int field_14;                                   // +0x14
    union { Tuple *prev; Tuple *ud_link; };          // +0x18
    union { int field_1c; unsigned operandFlags; };  // +0x1c
    unsigned short line;                            // +0x20
    unsigned short field_22;                        // +0x22
    union { int field_24; tagSYM *sym; };            // +0x24
    union { int field_28; tagSYM *reg; };            // +0x28
    union { int field_2c; tagSYM *indirectSym; };    // +0x2c
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34

    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static __int64 __fastcall MaxValForType(TupleType type);
    static __int64 __fastcall MinValForType(TupleType type);
    static Tuple *__fastcall MakeFloatConst(TupleType type, s_realt *r);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *t,
                                         void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *a);
    static Tuple *__fastcall GetListTail(Tuple *t);
    static Tuple *__fastcall MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           Tuple *c, Tuple *d, Tuple *e, unsigned short n,
                                           void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
};

// ---------------------------------------------------------------------------
// wpautl.obj: the low/high tuple range implied by a comparison.

// wpautl.obj's tuple types (initializers.cpp: 0x1008, 0x2008 and 0x5008).
extern TupleType g_103f9884, g_103f9888, g_103f988c;

static __forceinline unsigned IsInteger(Tuple *t) { unsigned is = (1 << t->type.BaseType()) & 0x1e; __assume(t != 0); return is; }
static __forceinline __int64 &ValueOf(Tuple *t) { return *(__int64 *)&t->field_28; }

// @ 0x1012d7c0 forced 0,1,3,4,6,8,9,10,11,12,32,33,22,23,24,25,26,27,28,7,5,13,14,15,16,17,18,19,2,30,31,20,21,29; frame align pad; prio _low$GSCopy$1 first; reg _relation$1 al; prio _high$GSCopy$1 first; reg _high$GSCopy$1 edi; reg _kind$GSCopy$1 ecx; reg t355 edx; reg s545 esi
unsigned char __fastcall WpaSetRangeHelper(Tuple *value, Tuple *type, Tuple **low, Tuple **high,
                                           unsigned char *flags, unsigned char *kind)
{
    __int64 delta = 0;
    *kind = 0;
    int isInt = IsInteger(type);
    int above;
    if (IsInteger(type) && *flags == 4) {
        delta = 1;
        *flags = 6;
        above = 1;
    } else if (isInt && *flags == 3) {
        delta = 1;
        *flags = 5;
        above = 0;
    } else {
        // A chain of tests in the order of the profile, not a switch.
        if (*flags == 2) {
            *flags = 1;
            *kind = 1;
        }
        unsigned char relation = *(volatile unsigned char *)flags;      // the original reads it again
        if (relation == 6)
            above = 1;
        else if (relation == 5)
            above = 0;
        else if (relation == 4)
            above = 1;
        else if (relation == 3)
            above = 0;
        else {
            *high = value;
            *low = value;
            return 1;
        }
    }
    s_realt real;
    if (above) {
        if (IsInteger(type)) {
            *low = Tuple::MakeIntConst(g_103f9884, ValueOf(value) + delta);
            *high = Tuple::MakeIntConst(g_103f9884, Tuple::MaxValForType(g_103f9884));
            if (type->type.bits == g_103f9888.bits) {
                __int64 max = Tuple::MaxValForType(g_103f9888);
                if (ValueOf(*low) > max)
                    return 0;
                ValueOf(*high) = max;
            }
        } else if (type->type.BaseType() == 5) {
            *low = value;
            *(unsigned long long *)&real.value = 0x7ff0000000000000;
            real.precision = 8;
            *high = Tuple::MakeFloatConst(g_103f988c, &real);
        }
    } else {
        if (IsInteger(type)) {
            *low = Tuple::MakeIntConst(g_103f9884, Tuple::MinValForType(g_103f9884));
            *high = Tuple::MakeIntConst(g_103f9884, ValueOf(value) - delta);
            if (type->type.bits == g_103f9888.bits) {
                __int64 min = Tuple::MinValForType(g_103f9888);
                if (min > ValueOf(*high))
                    return 0;
                ValueOf(*low) = min;
            }
        } else if (type->type.BaseType() == 5) {
            *(unsigned long long *)&real.value = 0xfff0000000000000;
            real.precision = 8;
            *low = Tuple::MakeFloatConst(g_103f988c, &real);
            *high = value;
        }
    }
    return 1;
}

// ---------------------------------------------------------------------------
// reader.obj: a memory copy rebuilt as an intrinsic.

struct tagNODE {
    char field_0[4];
    TupleType type;                                 // +4
    char field_8[4];
    unsigned short field_c;                         // +0xc
    unsigned short field_e;
    char field_10[0xc];
    unsigned char flags;                            // +0x1c
    char field_1d[0x13];
    unsigned char field_30;                         // +0x30
};

// What this function uses of the reader's tuple stack frame.
struct tagTUPSTACK {
    tagTUPSTACK *next;                              // +0
    void *held;                                     // +4
    Tuple *top;                                     // +8
    unsigned short field_c;                         // +0xc
    unsigned short field_e;
    Tuple *field_10;                                // +0x10
    tagTUPSTACK *prelist;                           // +0x14
    tagTUPSTACK *postlist;                          // +0x18
};

// The thread's block: the reader's registers at 0xdca0, 0xdcd0 and 0x108c4.
struct ReaderThreadState {
    char pad_0[0xdca0];
    TupleType field_dca0;
    char pad_dca4[0xdcd0 - 0xdca4];
    tagFUNC *field_dcd0;
    char pad_dcd4[0x108c4 - 0xdcd4];
    TupleType field_108c4;
};

extern int tls_index;                               // __tls_index
extern "C" unsigned long __readfsdword(unsigned long offset);
extern TupleType g_103ea4cc, g_103ea4bc;
Tuple *__fastcall RdrUnextract(tagTUPSTACK *stack, unsigned char *a, unsigned char *b);
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *stack, int a, TupleType type);
Tuple *__fastcall RdrRegenTupVal(tagTUPSTACK *stack);
void __fastcall RdrTopStackMerge(tagTUPSTACK **stack, Tuple **out, Tuple **outPrev, int flag);
Tuple *__fastcall MscProcessIntrinsic(tagFUNC *func, Tuple *t);
void __fastcall RdrHoistTupStack(tagTUPSTACK *stack);
Tuple *__fastcall RdrExtract(tagTUPSTACK *stack, TupleType type, unsigned long offset,
                            unsigned short bit, unsigned char count);

// Exchanges the first two frames of the chain (savant_b202.cpp has the same one).
static __forceinline void SwapTop(tagTUPSTACK **stack)
{
    tagTUPSTACK *s = *stack;
    *stack = s->next;
    s->next = (*stack)->next;
    (*stack)->next = s;
}

// ---------------------------------------------------------------------------
// wpabu.obj: the uses of a tuple in the bottom-up restrict analysis.

enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

struct tagFUNC;

// The WPA symbol: type at 0, the full symbol at +4 through the root link.
struct tagSYMBOL {
    char pad_0[0x34];
    unsigned char kind;                             // +0x34
};
struct tagSYM {
    int type;                                       // +0
    tagSYMBOL *symbol;                              // +4
    unsigned char field_8;                          // +8
    char pad_9[3];
    tagSYM *root;                                   // +0xc
};

// The thread block byte the pass sets while it walks an EH funclet.
struct WpaBUThreadState {
    char pad_0[0x115a8];
    unsigned char field_115a8;
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

int WpaSymCanBeRestrict(tagSYM *sym);
int WpaSymIsGlobal(tagSYM *sym);
int WpaSymIsRestrict(tagSYM *sym, int user);
void WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE phase);
void __fastcall WpaBottomUpSetSymNoRestrict(tagSYM *sym, Tuple *t, WPA_PHASE phase);
int WpaTupCanConsiderRestrictSym(Tuple *t);
Tuple *WpaBUFindDef(Tuple *use, Tuple *operand);
int WpaBUOpargIsRestrict(Tuple *t, int a, WPA_PHASE phase);
int WpaBUTupUsedInRestrictSafeContextOnly(Tuple *t, int allowCopy, int arithmetic, WPA_PHASE phase);
int WpaIsRestrictByDesignParam(tagFUNC *func, tagSYM *sym);
void WpaBUSetNotRestrictAddrExprChain(Tuple *use, Tuple *operand, WPA_PHASE phase);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *symbol, unsigned value);
Tuple *EhFuncletTuples(Tuple *t);

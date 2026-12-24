// Moving one instruction of a loop block to the loop's landing pad, when it computes the same value on every
// iteration (GoptInvariantCodeMotion).

// build: ltcg
#include "accessors.h"

class Tuple;
struct tagBV;
struct tagSYM;

enum tagMEMPOOL { Mempool_0 = 0 };

enum {
    OP_ASSIGN = 0x510,
    OP_52C = 0x52c,
    OP_52D = 0x52d,
    OP_INTRINSIC = 0x553,
};

struct tagHSHENTRY {
    char field_0[0xc];
    Tuple *operands;                                // 0x0c: the operands of the expression
};

struct tagSYM {
    char field_0[0x18];
    Tuple *definition;                              // 0x18
    tagHSHENTRY *value;                             // 0x1c: the expression this symbol stands for
    unsigned long number;                           // 0x20: its bit in the symbol vectors
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;
    char field_e[0x12];
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union {                                         // 0x24
        tagSYM *sym;                                //   operands
        struct {                                    //   instructions
            unsigned char pendingFolds;
            unsigned char cseState;                 //     0x12: do not move; 3: copy rather than move
        };
    };
    int field_28;
    tagSYM *resultSym;                              // 0x2c: what an assignment computes
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char field_38[0x10];
    unsigned short intrinNum;                       // 0x48

    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flags);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall Unlink(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

#pragma pack(push, 4)
struct tagSBVNODE {
    unsigned long firstBit;                         // 0x00
    unsigned __int64 bits;                          // 0x04
    tagSBVNODE *next;                               // 0x0c
};
#pragma pack(pop)
struct tagBV {
    tagSBVNODE *head;
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    char field_4[0x48];
    tagBV *altered;                                 // 0x4c
    tagBV *hoisted;                                 // 0x50: symbols given a value by hoisted instructions
};

struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *first;                                // 0x14
    tagBLOCK *last;                                 // 0x18
};

struct tagINTR_INFO {
    unsigned __int64 flags;                         // 0x40: may be shared
    char field_8[0x10];
};
extern const tagINTR_INFO Intrin_attrs[];
extern const unsigned __int64 BIT_masks[];

struct ThreadState {
    char field_0[0xde08];
    tagBV *available;                               // 0xde08: values that are available
    char field_de0c[0xde18 - 0xde0c];
    tagBV *field_de18;                              // 0xde18
    tagBV *field_de1c;                              // 0xde1c
    char field_de20[8];
    tagBV *invariant;                               // 0xde28: symbols invariant in the loop
    tagBV *field_de2c;                              // 0xde2c
    tagBV *safe;                                    // 0xde30: symbols safe to compute where the block dominates the exits
    char field_de34[4];
    tagBV *field_de38;                              // 0xde38
    char field_de3c[0xde54 - 0xde3c];
    Tuple *landingPad;                              // 0xde54: the insertion point in the landing pad
    char field_de58[0x1073c - 0xde58];
    int probeKind;                                  // 0x1073c
};
__declspec(thread) ThreadState tls_0;

CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(definition)

void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
int __fastcall GoptEquivClassIsLive(tagSYM *sym, tagBV *set1, tagBV *set2);
void __fastcall GoptGenSym(tagSYM *sym);
int __fastcall GoptInvariantCodeMotionOk(Tuple *t);
int __fastcall MscWantToCSEIntrin(Tuple *t);
int __fastcall CgiIntrinProducesFlow(unsigned short op);

// Operand kinds 1 and 2 name a symbol.
static __forceinline int IsSymRef(Tuple *leaf)
{
    int isRef = (1 << Read_kind(leaf)) & 6;
    if (!isRef)
        return 0;
    return isRef;
}

static __forceinline tagSBVNODE *SbvFindNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    for (tagSBVNODE *n = bv->head; n; n = n->next)
        if (n->firstBit >= first) {
            if (n->firstBit != first)
                return 0;
            return n;
        }
    return 0;
}

static __forceinline int SbvTest(tagBV *bv, unsigned long bit)
{
    tagSBVNODE *n = SbvFindNode(bv, bit);
    if (!n)
        return 0;
    return (n->bits & BIT_masks[bit & 63]) != 0;
}

// SbvTestBit has a body here because the whole-program build knew that it only reads the vector: a load made before the
// call may be repeated after it.
__declspec(noinline) unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit)
{
    return SbvTest(bv, bit) != 0;
}

// The definitions of the temporaries an address is made of go to the landing pad ahead of it.
static __forceinline void HoistDefinitions(Tuple *t)
{
    for (Tuple *s = t->src; s; s = s->next) {
        if (IsSymRef(s) && Read_definition(Read_sym(s))) {
            Tuple::Unlink(Read_definition(Read_sym(s)));
            Tuple::InsertBefore(tls_0.landingPad, Read_definition(Read_sym(s)));
        }
    }
}

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> GenFiber;

// The bodies of two more: neither uses edx, and the first does not look at the instruction.
__declspec(noinline) int __fastcall MscCanCSEIntrin(unsigned short op, Tuple *)
{
    switch (op) {
    case 0x140:
        return !GenFiber.value;
    default:
        return 0;
    }
}

__declspec(noinline) int __fastcall PogoMdIntrinIsCall(unsigned short op)
{
    int opcode = op;
    return opcode == 0xd8 || opcode == 0xdb || opcode == 0x11e || opcode == 0x12b || (opcode > 0x150 && opcode <= 0x152);
}

// Returns null when t was moved (or copied) out of the loop, and t itself when it has to stay.
// @ 0x1015c7c0 forced 0,1,2,5,6,7,12,13,19,20,9,10,11,3,4,14,15,16,17,18,8,21,46,47,75,23,24,25,26,48,49,28,29,30,33,34,35,31,32,38,39,40,41,42,43,44,45,27~,22,73,74~,36,37,50,51,52,53,92,93,94,95,76,77,89,90,91,78,79,80,98,54,55,56,57,72,70,62,63,64,67,68,65,66,58,59,60,61,81,69,71~,82,83,84,87,88,85,86/99,100,96,97,101,102; speed off; counts entry=347082 fill L5#1=58263/288819 L6#1=47512/241307 L9#1=168286/67654 L12#2=45606/152 L15#2=29446/16160 L25#1=14927/8227 L25#3=14495/432 L28#1=22788/75 L31#1=20630/2158 L41#1=22788/75 L44#1=7820/14968 L44#2=14964/4 L53#1=2158/20630 L53#2=20630/68 L65#1=15642/5769 L61#1=20630/37246 L62#2=7335/15835 L63#1=15835/52 L80#1=22788/75 L82#1=22788/75 L87#1=20630/2158 L89#1=20630/68 L98#1=22626/162 L25#2=8227/27 L45#1=7631/193 L47#1=161/32 L47#2=1/32 L47#3=32/1 L68#3=2506/22 L35#1=2158/0 L35#4=2158/7 L36#1=1/0 L25#5=75/22788 L99#2=162/1; reg t999 eax; reg t1001 eax; reg s1209 edx; reg s1217 edx; spill t1038; frame align pad; reg _number$1#1 ecx; order 3 6 < 3
Tuple *__fastcall GoptInvariantCodeMotion(Tuple *t, tagLOOP *loop, unsigned char dominates)
{
    Tuple *dst = t->dst;
    tagSYM *sym;

    if (t->opcode != OP_ASSIGN) {
        if (!dst || !IsSymRef(dst))
            return t;
        sym = dst->sym;
        if (!sym->value)
            return t;
    } else {
        if (IsSymRef(dst) && dst->sym->definition)
            return t;
        sym = t->resultSym;
        if (!IsSymRef(dst) || GoptEquivClassIsLive(dst->sym, tls_0.field_de18, tls_0.field_de38))
            return t;
    }

    unsigned long number = sym->number;
    if (!SbvTest(tls_0.available, number))
        return t;

    if (!(dominates && SbvTestBit(tls_0.safe, number))
        && !SbvTestBit(tls_0.invariant, number)
        && !(tls_0.field_de2c && SbvTestBit(tls_0.field_de2c, number)))
        return t;

    if (Tuple::QuerySideEffectHelper(t, 1))
        return t;

    if (t->opcode == OP_INTRINSIC) {
        unsigned short op = t->intrinNum;
        if (((Intrin_attrs[op].flags & 0x40) || MscCanCSEIntrin(op, t))
            && MscWantToCSEIntrin(t)
            && tls_0.probeKind == 1) {
            if (PogoMdIntrinIsCall(op) || CgiIntrinProducesFlow(op))
                return t;
        }
    }

    if (dst->next)
        return t;

    if (t->opcode == OP_52C || t->opcode == OP_52D) {
        if (t->next->opcode == OP_ASSIGN) {
            if (!Tuple::CmpLeafs(t->dst, t->next->src)
                && !(Tuple::CmpLeafs(t->next->dst, t->src) && Tuple::CmpLeafs(t->next->dst, t->src->next)))
                return t;
        }
    }

    // Every operand has to be invariant as well.
    if (t->kind == 0x12 || t->kind == 0x10) {
        for (Tuple *s = sym->value->operands; s; s = s->next) {
            if (IsSymRef(s) && s->sym->value) {
                if (!GoptInvariantCodeMotionOk(s))
                    return t;
            }
        }
    } else {
        for (Tuple *s = t->src; s; s = s->next) {
            if (IsSymRef(s) && s->sym->value) {
                if (!GoptInvariantCodeMotionOk(s))
                    return t;
            } else if (s->kind == 6) {
                // A load through a pointer that may be skipped must not use a base defined inside the loop.
                Tuple *address = s->src;
                if (address && !dominates && !SbvTestBit(tls_0.invariant, number)) {
                    unsigned long base = address->sym->number;
                    tagBLOCK *b = loop->first;
                    for (tagBLOCK *end = loop->last->next; b != end; b = b->next) {
                        if (SbvTestBit(b->altered, base))
                            return t;
                    }
                }
            }
        }
    }

    if (t->cseState == 0x12)
        return t;
    if (t->cseState == 3)
        t = Tuple::Copy(t, Mempool_0);
    else
        Tuple::Unlink(t);

    if (t->kind == 0x12)
        HoistDefinitions(t);
    else if (t->kind == 0x10)
        HoistDefinitions(t);

    Tuple::InsertBefore(tls_0.landingPad, t);
    GoptGenSym(sym);
    SbvSetBit(loop->first->hoisted, number);
    SbvSetBit(tls_0.invariant, number);
    SbvSetBit(tls_0.field_de1c, number);

    if (t->opcode == OP_ASSIGN) {
        if (IsSymRef(dst) && dst->sym->value) {
            unsigned long dstNumber = t->dst->sym->number;
            SbvSetBit(loop->first->hoisted, dstNumber);
            SbvSetBit(tls_0.invariant, dstNumber);
            SbvSetBit(tls_0.field_de1c, dstNumber);
        }
    } else {
        t->line = 0;
    }
    return 0;
}

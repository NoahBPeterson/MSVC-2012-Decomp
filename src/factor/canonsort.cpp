// build: /O2 /Zc:wchar_t-
// FactCanonSort (factor.obj): weighs a pure expression tree bottom up and sorts the operands of its commutative
// operators by that weight, larger first. OptPureExpr runs it on the tree it returns, FactVar before its own sorts.
// The profile had it compiled for speed (each 1 << kind loads its 1 with a full move); its 8-aligned frame needs
// frame:align=on besides (docs/codegen.md, "The frame"). /Zc:wchar_t- types the assert's file name as
// `const unsigned short *`, as the public name of assert has it.
#include "context.h"
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
inline void __cdecl operator delete(void *, void *) {}
char *getmem(unsigned, unsigned);

class TupleType {
public:
    unsigned bits;              // bits 0..11: the size in bytes; bits 12..16: the base type (2 and 4: unsigned)
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM;

class Tuple {
public:
    void *vtable;
    Tuple *next;                // +0x04
    unsigned long opcode;       // +0x08
    unsigned char kind;         // +0x0c
    unsigned char flags;
    unsigned char allocationFlags;  // +0x0e: bit 0 once the tuple is allocated
    unsigned char condition;
    TupleType type;             // +0x10
    int field_14;
    unsigned weight;            // +0x18 (Tuple::prev): the sort weight while the tree is weighed
    unsigned operandFlags;      // +0x1c
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYM *sym;            // +0x24 of a symbol leaf
        unsigned char mode;     // +0x24 of an instruction: 2 a pure expression
    };
    int field_28;
    int field_2c;
    Tuple *src;                 // +0x30: the operands; of a memory leaf, its base
    Tuple *dst;                 // +0x34: the results; of a memory leaf, its index

};

// The symbol behind a register or temporary operand.
struct tagSYM {
    char field_0[0x18];
    Tuple *definition;          // +0x18: the single tuple that defines it, when it has one
};

unsigned __fastcall OptHashNode(Tuple *t);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
extern TupleType g_103e7354;                // an integer type, set at startup

// The accessors are plain reads. That c2 repeats a read of kind, sym, definition or weight, instead of carrying the
// value to its use, comes from the one assertion behind the loops of FactCanonSort.
static __forceinline unsigned char KindOf(Tuple *t) { return t->kind; }
static __forceinline Tuple *SrcOf(Tuple *t) { return t->src; }
static __forceinline Tuple *DstOf(Tuple *t) { return t->dst; }
static __forceinline tagSYM *SymOf(Tuple *t) { return t->sym; }
static __forceinline Tuple *DefOf(tagSYM *sym) { return sym->definition; }

// The weight: bits 24..31 the Sethi-Ullman number, 16..23 the node count, 0..15 the hash (OptHashNode).
#define WEIGHT(t) ((t)->weight)
static __forceinline unsigned WeightOf(Tuple *t) { return WEIGHT(t); }
#define WEIGHT_COUNT(t) ((WeightOf(t) >> 16) & 0xff)
#define WEIGHT_SU(t) (WeightOf(t) >> 24)
#define MAKE_WEIGHT(su, count, hash) (((hash) & 0xffff) | (((unsigned char)(count) | (su) << 8) << 16))

// Tuple kinds: 1 and 2 are symbol leaves, 5 and 6 memory leaves, 7 and 8 constants; 1..11 are leaves, the rest
// instructions (14 a call, 0x12 an intrinsic).
// The mask is kept in a local for the original's `and` (docs/codegen.md).
static __forceinline int KindMask(Tuple *t, int kinds) { int mask = (1 << KindOf(t)) & kinds; return mask; }
#define IS_SYM_LEAF(t) KindMask(t, 6)
#define IS_MEM_LEAF(t) KindMask(t, 0x60)
#define IS_LEAF(t) KindMask(t, 0xffe)
#define IS_CONST(t) KindMask(t, 0x180)

// The single tuple that defines a symbol leaf's symbol, or null.
#define DEFINITION(t) DefOf(SymOf(t))
#define HAS_DEF(t) ((t) && IS_SYM_LEAF(t) && DEFINITION(t))

// A function of its own in the 2005 and 2008 compilers; the same helper as in src/optimize/leftweight.cpp. The profile
// had it inlined at both calls.
static __forceinline unsigned OptNodeComplexity(Tuple *t)
{
    unsigned su, count;
    if (IS_LEAF(t)) {
        count = !IS_CONST(t);
        return MAKE_WEIGHT(0, count, OptHashNode(t));
    } else {
        Tuple *operand = SrcOf(t), *next;
        if (operand) {
            count = WEIGHT_COUNT(operand) + 1;
            su = WEIGHT_SU(operand);
            for (operand = operand->next; operand; operand = next) {
                next = operand->next;
                count += WEIGHT_COUNT(operand);
                if (WEIGHT_SU(operand) > su)
                    su = WEIGHT_SU(operand) + 1;
                else if (WEIGHT_SU(operand) == su)
                    su++;
            }
        } else {
            su = 0;
            count = 0;
        }
        if (KindOf(t) == 0xe)
            su += 7;
        else if (KindOf(t) == 0x12)
            su += 5;
    }
    return MAKE_WEIGHT(su, count, OptHashNode(t));
}

// The order of the sort, larger weights first: 0x100aabb0 (src/optimize/cmphash.cpp), inlined into the merge. There a's
// weight is read first; here b's has to be, or c2 does not put a's into the compare.
static __forceinline int OptCmpHashVal(Tuple *a, Tuple *b)
{
    unsigned y = b->weight, x = a->weight;
    if (x < y)
        return 1;
    return x == y ? 0 : -1;
}

// An integer constant. The first 0x24 bytes of a tuple, as its constructors see them, stand in a class of their own:
// the view of Tuple above is larger than the 0x30 bytes of an integer constant.
class __declspec(novtable) TupleHead {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    char field_14[0x10];
    __forceinline TupleHead(unsigned char k) : kind(k) {}
};
class IntConstTuple : public TupleHead {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_24;
    __int64 ival;               // +0x28
    __forceinline IntConstTuple() : TupleHead(7) {}
};

// Tuple::MakeIntConst (0x100ae7a0, src/tuple/makeintconst.cpp) and MscMergeSort<Tuple> with its merge (0x1016ede0,
// src/factor/mergesort.cpp: a stable bottom-up merge sort of a linked list) are written out where the profile inlined
// them. The counts in the marker are a guess that gives the original's code, not the recorded profile.
// @ 0x100ac2c0 forced 0,2,3,4,111,5,6,7,8,9,10,11,12,13,14,15,53,54,55,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,56,71,72,96,97,74,75,58,76,60,52,1,66,67,68,69,95,86,87,88,89,90,91,92,93,94,113,114,115,103,102,100,101,109,110,104,105,112,107,106,108,73,70,77,119,116,117,118,57,59/61,78,79,80,98,99,81,82,62,83,63,64,84,85,65,120,121,122,123,124,51; counts entry=100000 @5=5 @6=95 @11=1 @12=99 @17=55 @18=45 @29=20 @30=80 @41=60 @42=40 @57=85 @58=15 @65=10 @66=90 @77=10 @78=90 @93=60 @94=40 @101=60 @102=40 @113=20 @114=80 @137=5 @138=95 @149=5 @150=95 @165=5 @166=95 @185=80 @186=20 @233=85 @234=15 @245=90 @246=10 @247=20 @248=80 @253=1000 @254=0 @309=1 @310=999 @317=80 @318=20 @337=1 @338=99 @341=99 @342=1 @345=8940 @346=11920 @349=1060 @350=10860 @353=9725 @354=860 @355=0 @356=10860 @357=1135 @358=11445 @361=10585 @362=860 @365=10585 @366=1135 @369=9725 @370=1720 @381=80 @382=20 @401=1 @402=999 @405=999 @406=1 @409=9430 @410=2155 @411=0 @412=10585 @413=11585 @414=1155 @421=1310 @422=10275 @425=1155 @426=9430 @429=10585 @430=11305 @433=1 @434=999 @437=1000 @438=0 bi@345.0=0:0:0 bi@357.0=0:0:0 bi@369.0=0:0:0 bi@429.0=0:0:0 fill; frame align on; cse L142#24 off; swap 273; cse L23#10 off; swap 351; prio _mergedBase$1 first; reg _t$1 ebx; reg _operand$1#1 ecx; prio _x$1 last; prio _y$1 last; prio s1703 last; prio _width$1 last; prio _j$1 last; spill _count$1#1; reg _count$1#3 eax; order 74 6 < 4; recalcload _x$1 off; recalcload _y$1 off; spill _y$1#1
void FactCanonSort(Tuple *t)
{
    Tuple *s;
    if (IS_LEAF(t))
        return;
    for (s = t->src; s; s = s->next) {
        if (IS_SYM_LEAF(s) && DEFINITION(s)) {
            // A temporary stands for its defining node when that node belongs to the pure tree (weighed already),
            // and weighs nothing otherwise.
            if (DEFINITION(s)->mode == 2)
                WEIGHT(s) = WEIGHT(DEFINITION(s));
            else
                WEIGHT(s) = 0;
        } else if (IS_MEM_LEAF(s) && (HAS_DEF(SrcOf(s)) || HAS_DEF(DstOf(s)))) {
            // Memory through temporaries: the weights of the base's and the index's definitions, or'ed.
            WEIGHT(s) = 0;
            if (HAS_DEF(SrcOf(s)))
                WEIGHT(s) = WEIGHT(DEFINITION(SrcOf(s)));
            if (HAS_DEF(DstOf(s)))
                WEIGHT(s) |= WEIGHT(DEFINITION(DstOf(s)));
        } else if (!IS_LEAF(s))
            FactCanonSort(s);
        else
            WEIGHT(s) = OptNodeComplexity(s);
    }
    for (s = t->dst; s; s = s->next)
        if (IS_MEM_LEAF(s) && HAS_DEF(SrcOf(s)))
            WEIGHT(s) = WEIGHT(DEFINITION(SrcOf(s)));
    switch (t->opcode) {
    case 0x52c: case 0x52e: case 0x531: case 0x532: case 0x533: case 0x53f: case 0x540: {
        // The commutative operators (Tuple::IsOpcodeCommutative's set): t->src = MscMergeSort(t->src, OptCmpHashVal, 0)
        Tuple *list = t->src;
        bool had;
        if (list)
            had = true;
        else
            had = false;
        Tuple *headTuple = tlsContext.freeTuples[0x30];             // Tuple::MakeIntConst(g_103e7354, 0)
        TupleType headType = g_103e7354;
        if (headTuple) {
            tlsContext.freeTuples[0x30] = headTuple->next;
            memset(headTuple, 0, sizeof(IntConstTuple));
        } else {
            headTuple = (Tuple *)getmem(0, sizeof(IntConstTuple));
        }
        headTuple->allocationFlags |= 1;
        IntConstTuple *headConst = ::new(headTuple) IntConstTuple;
        headConst->opcode = 0x4f7;
        headConst->type = headType;
        int headShift = (8 - (headType.bits & 0xfff)) * 8;
        unsigned headBase = (headType.bits >> 12) & 0x1f;
        __int64 headValue = 0;
        if (headBase == 2
            || headBase == 4)
            headValue &= ~0ULL >> headShift;
        else
            headValue = (headValue << headShift) >> headShift;
        headConst->ival = headValue;
        headTuple->next = list;
        Tuple *left = 0, *right = 0;
        for (int width = 1; left != headTuple->next
             && right != headTuple->next; width *= 2) {
            Tuple *prev = headTuple;
            Tuple *run = headTuple->next;
            while (run) {
                Tuple *q = run;
                left = run;
                for (int i = 1; q->next
                     && i < width; ++i)
                    q = q->next;
                right = q->next;
                if (!right) {
                    prev->next = left;
                    right = 0;                  // it is null already; keeps the compiler from reading it back
                    break;
                }
                q->next = 0;
                q = right;
                for (int j = 1; q->next
                     && j < width; ++j)
                    q = q->next;
                run = q->next;
                q->next = 0;
                // merge(left, right, OptCmpHashVal, &prev)
                Tuple *a = left, *b = right;
                Tuple *mergedTuple = tlsContext.freeTuples[0x30];   // Tuple::MakeIntConst(g_103e7354, 0)
                TupleType mergedType = g_103e7354;
                if (mergedTuple) {
                    tlsContext.freeTuples[0x30] = mergedTuple->next;
                    memset(mergedTuple, 0, sizeof(IntConstTuple));
                } else {
                    mergedTuple = (Tuple *)getmem(0, sizeof(IntConstTuple));
                }
                mergedTuple->allocationFlags |= 1;
                IntConstTuple *mergedConst = ::new(mergedTuple) IntConstTuple;
                mergedConst->opcode = 0x4f7;
                mergedConst->type = mergedType;
                int mergedShift = (8 - (mergedType.bits & 0xfff)) * 8;
                unsigned mergedBase = (mergedType.bits >> 12) & 0x1f;
                __int64 mergedValue = 0;
                if (mergedBase == 2
                    || mergedBase == 4)
                    mergedValue &= ~0ULL >> mergedShift;
                else
                    mergedValue = (mergedValue << mergedShift) >> mergedShift;
                mergedConst->ival = mergedValue;
                Tuple *last = mergedTuple;
                while (a) {
                    if (!b)
                        break;
                    if (OptCmpHashVal(a, b) <= 0) {
                        last->next = a;
                        last = a;
                        a = a->next;
                    } else {
                        last->next = b;
                        last = b;
                        b = b->next;
                    }
                }
                if (b)
                    last->next = b;
                else
                    last->next = a;
                while (last->next)
                    last = last->next;
                prev->next = mergedTuple->next;
                prev = last;
            }
        }
        t->src = headTuple->next;
        bool has;
        if (t->src)
            has = true;
        else
            has = false;
        if (had != has)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\factor.c", 0x375);
        __assume(t != 0);       // that an assertion stood here is inferred from the reads; what it said is not known
        break;
    }
    }
    WEIGHT(t) = OptNodeComplexity(t);
}

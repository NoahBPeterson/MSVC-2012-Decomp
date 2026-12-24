// build: ltcg
// storecombine.obj: whether two binary ops compute the same SSA values over compatible memories.
#include "chain_table.h"

extern "C" void _ReadBarrier(void);
#pragma intrinsic(_ReadBarrier)

struct tagSYM {
    char field_0[8];
    unsigned char kind;                                // +8
    char field_9[3];
    int id;                                            // +0xc
    char field_10[0x10];
    unsigned number;                                   // +0x20
};

extern const long long Opcode_dope[];                  // ?Opcode_dope@@3QB_JB
extern const unsigned long RegAttrib[];                 // ?RegAttrib@@3QBKB

struct DefInfo { int uses; int field_4, field_8; };
// One struct for the thread state, named after where the link of this file starts it (docs/codegen.md).
struct ThreadState { char field_90[0x114cc - 0x90]; DefInfo *definitions; };
extern __declspec(thread) ThreadState tls_90;

Tuple *PpSsaFindDef(Tuple *, Tuple **);
int MscIsTupCopy(Tuple *, int);
int PpSsaIsMemLeaf(Tuple *, long *);
int PpSsaAreMemsCompatible(Tuple *, Tuple *, long);
Tuple *PpSsaDefInRange(Tuple *, Tuple *, Tuple *);

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

static __forceinline const TupleType &typeOf(Tuple *t)
{
    __assume(t != 0);
    return t->type;
}

// A vector type, or one of the base types 12 to 14 when it fits an XMM register.
static __forceinline bool isVectorType(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
           TupleType::EquivType(type, g_103e7368) ||
           (((type.bits >> 12) & 0x1f) == 12 && ((unsigned short)type.bits & 0xfff) <= 16) ||
           (((type.bits >> 12) & 0x1f) == 13 && ((unsigned short)type.bits & 0xfff) <= 16) ||
           (((type.bits >> 12) & 0x1f) == 14 && ((unsigned short)type.bits & 0xfff) <= 16);
}

// The real body (0x10067fe0, src/misc/istupcopy.cpp): the link drops the argument nobody reads, and knows that ecx is lost.
__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch ((unsigned)t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x344: case 0x345:
        return 1;
    case 0x32b:
        return 1;
    case 0x151: case 0x33c:
        if (!isVectorType(typeOf(t->src)) || !isVectorType(typeOf(t->dst)))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (((unsigned short)typeOf(t).bits & 0xfff) < 16)
            return 1;
        break;
    }
    return 0;
}

// The real body (0x100804f0, src/ssapeepscommon/definitions.cpp): the link sees that the address of `use` does not escape.
__declspec(noinline) Tuple *PpSsaFindDef(Tuple *use, Tuple **definition)
{
    Tuple *def = use->ud_link;
    *definition = def;
    if (def) {
        int tag = def->field_14 & 3;
        __assume(tag <= 3);
        if ((unsigned char)tag == 2)
            return def->ud_link;
    }
    return 0;
}

// 1 << kind in a local, returned by value: keeps the full-width `and`s.
static __forceinline int In(unsigned kind, int kinds)
{
    int mask = 1 << kind & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsKind(unsigned char kind, int wanted) { return kind == wanted; }
// Accessors with an assume: each test reads the operand again, as the original does.
static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline tagSYM *RegOf(Tuple *t) { __assume(t != 0); return t->reg; }
// The four operands each have copies of their own (Use), because the profile differs from one to the next.
// The second one reads the kind again here; the barrier gives that read.
template<int Use> static __forceinline int IsMemoryKind(Tuple *t) { return In(KindOf(t), 0x60); }
template<> static __forceinline int IsMemoryKind<1>(Tuple *t)
{
    _ReadBarrier();
    return In(t->kind, 0x60);
}
template<int Use> static __forceinline int IsPhysReg(Tuple *t) { return IsKind(KindOf(t), 1) && RegOf(t) && RegOf(t)->kind == 1; }
template<int Use> static __forceinline int HasSsaDef(Tuple *t)
{
    if (!In(KindOf(t), 6) && !IsMemoryKind<Use>(t))
        return 0;
    if (IsPhysReg<Use + 4>(t) && RegAttrib[RegOf(t)->number] & 4)
        return 0;
    if (!t->ud_link)
        return 0;
    return 1;
}

// @ 0x10172560 forced 0,1,2,5,6,7,8,9,10,11,12,13,78,3,4,15,16,17,58,59,60,72,73,62,61,63,64,65,66,69,70,71,74,75,81,82,83,84,76,77,14,18,19,20,21,34,35,38,39,40,37,22,23,24,25,31,32,33,41,42,26,27,28,44,85,43,36/67,68,79,80,29,30,45,46,47,52,53,48,54,55,56,57,49,50,51; lines docs/forced/10172560.txt
int __fastcall PpSsaAreBinaryOpsMatched(Tuple *a, Tuple *b, Chaintbl &table)
{
    if (!(Opcode_dope[b->opcode] & 0x1000))
        return 0;
    if (!(Opcode_dope[a->opcode] & 0x1000))
        return 0;
    if (b->opcode != a->opcode)
        return 0;

    Tuple *mem1 = b->src->next;
    Tuple *def1;
    {
        Tuple *use;
        def1 = PpSsaFindDef(b->src, &use);
        if (!def1 || !MscIsTupCopy(def1, 0))
            return 0;
        DefInfo **definitions = &tls_90.definitions;
        unsigned number = (unsigned)use->field_14 >> 2;
        if ((*definitions)[number].uses != 1)
            return 0;
    }
    Tuple *mem2 = a->src->next;
    Tuple *def2;
    {
        Tuple *use;
        def2 = PpSsaFindDef(a->src, &use);
        if (!def2 || !MscIsTupCopy(def1, 0))
            return 0;
        DefInfo **definitions = &tls_90.definitions;
        unsigned number = (unsigned)use->field_14 >> 2;
        if ((*definitions)[number].uses != 1)
            return 0;
    }

    if (IsPhysReg<0>(mem1) && HasSsaDef<0>(mem1)) {
        Tuple *d = mem1->ud_link;
        if (!MscIsTupCopy(def2, 0))
            return 0;
        Tuple *s = SrcOf(def2);
        if (!IsPhysReg<1>(SrcOf(def2)) || !HasSsaDef<1>(SrcOf(def2)) || s->ud_link != d)
            return 0;
    } else {
        if (!PpSsaIsMemLeaf(mem1, 0))
            return 0;
        if (!PpSsaAreMemsCompatible(def2->src, mem1, table.minSize))
            return 0;
    }

    if (IsPhysReg<2>(mem2) && HasSsaDef<2>(mem2)) {
        Tuple *d = mem2->ud_link;
        if (!MscIsTupCopy(def1, 0))
            return 0;
        if (!IsPhysReg<3>(SrcOf(def1)) || !HasSsaDef<3>(SrcOf(def1)) || SrcOf(def1)->ud_link != d)
            return 0;
    } else {
        if (!PpSsaIsMemLeaf(mem2, 0))
            return 0;
        if (!PpSsaAreMemsCompatible(def1->src, mem2, table.minSize))
            return 0;
    }

    int result = 1;
    if (PpSsaDefInRange(def1, b->prev, def1->src) ||
        PpSsaDefInRange(def1, b->prev, mem1) ||
        PpSsaDefInRange(def2, a->prev, def2->src) ||
        PpSsaDefInRange(def2, a->prev, mem2))
        result = 0;
    return result;
}

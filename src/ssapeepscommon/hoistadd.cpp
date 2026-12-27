// build: ltcg /Zc:wchar_t-
// Hoist a constant or symbol displacement into the definition of an add operand.
#include "accessors.h"

enum tagMEMPOOL { MP_DEFAULT };
struct tagBV;
struct tagSYM {
    char pad[8];
    unsigned char kind;
    char pad_9[3];
    tagSYM *base;                                // 0x0c
    char pad_10[0x10];
    unsigned number;                             // 0x20
    int size;                                    // 0x24
    int offset;                                  // 0x28
    char pad_2c[0x38];
};
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &t) : bits(t.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char pad_d[3];
    TupleType type;
    unsigned ssaKind : 2;
    unsigned ssa : 30;                                // 0x14
    union { Tuple *def; Tuple *prev; };              // 0x18
    unsigned scale : 4;                          // 0x1c
    unsigned field_1c : 28;
    int field_20;
    union { tagSYM *sym; tagBV *regs; };
    union {
        __int64 value;                           // 0x28
        struct {
            tagSYM *reg;                         // 0x28
            union { tagSYM *symbol; int field_2c; }; // 0x2c
        };
    };
    Tuple *src, *dst;
    long offset;                                 // 0x38

    static Tuple *FindDstRegInterf(Tuple *, tagSYM *);
    static void RemoveSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void Free(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeIntConst(TupleType, __int64);

};
struct DefUses { unsigned count, capacity; void *list; };
struct TargetOptions { char pad[0x364]; unsigned char vex; };
// The standalone LTCG link places this part of the thread block at +0x140.
struct HoistTls {
    char field_140[0x850 - 0x140];
    TargetOptions *options;                      // 0x850
    char pad_854[0x113f4 - 0x854];
    tagSYM *regs;                                // 0x113f4: the physical registers
    char pad_113f8[0x114cc - 0x113f8];
    DefUses *uses;                               // 0x114cc: SSA uses of each definition
};
extern __declspec(thread) HoistTls tls_140;
extern const unsigned long RegAttrib[];
extern const int Vex_Opcodes[];
__declspec(noreturn) void assert(const unsigned short *, int);
int PpCanPropagateForward(Tuple *, Tuple *, Tuple *);
int PpSsaOperandTupleIsLive(Tuple *, Tuple *);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
unsigned SsaAddForwardEdge();
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

// The link knows this callee: FindDstRegInterf writes no memory, so t->src is still known after a call of it.
// SbvTestBit is a stand-in that only reads, as the original does.
struct SbvNode { SbvNode *next; unsigned long base; unsigned long bits[1]; };
struct tagBV { SbvNode *first; };
__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    unsigned long base = bit & ~31;
    for (SbvNode *n = bv->first; n; n = n->next)
        if (n->base == base)
            return (n->bits[0] >> (bit & 31)) & 1;
    return 0;
}

__forceinline bool overlaps(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

__declspec(noinline) Tuple *Tuple::FindDstRegInterf(Tuple *instr, tagSYM *sym)
{
    tagSYM *base = sym->base;
    Tuple *p;
    for (p = instr->dst; p; p = p->next) {
        if (p->kind == 1) {
            tagSYM *reg = p->reg;
            if (reg && reg->base == base && overlaps(reg, sym))
                break;
        } else if (p->kind == 10 && SbvTestBit(p->regs, base->number)) {
            break;
        }
    }
    return p;
}

// Tuple::Remove never reads its second argument: with its body here the link leaves edx alone at the call.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// Accessors: the original reads the member again at each use. The assertion after the read keeps the value in a register.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline Tuple *NextOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->next;
}

static __forceinline Tuple *DstOf(Tuple *t)
{
    __assume(t != 0);
    return t->dst;
}

static __forceinline Tuple *SrcOf(Tuple *t)
{
    __assume(t != 0);
    return t->src;
}

static __forceinline unsigned ScaleOf(Tuple *t)
{
    unsigned scale = t->scale;
    __assume(t != 0);
    return scale;
}

static __forceinline unsigned char HasVex(TargetOptions *options)
{
    unsigned char vex = options->vex;
    __assume(options != 0);
    return vex;
}

// The value of an integer constant.
static __forceinline long ValueOf(Tuple *leaf)
{
    __int64 value = leaf->value;
    _ReadWriteBarrier();
    return (long)value;
}

// Without a barrier: the original negates the low half before it stores the high one.
static __forceinline long NegatedValueOf(Tuple *leaf)
{
    __int64 value = leaf->value;
    __assume(leaf != 0);
    return -(long)value;
}

// A stand-in that only reads, as the original does: with a body here the link knows that the call writes no memory.
__declspec(noinline) int PpSsaOperandTupleIsLive(Tuple *t, Tuple *other)
{
    unsigned steps = 0;
    for (Tuple *p = t->next; p && p->kind != 0xe; p = p->next) {
        for (Tuple *q = p->src; q; q = q->next)
            if (q->reg == other->reg)
                return 1;
        for (Tuple *q = p->dst; q; q = q->next)
            if (q->reg == other->reg)
                return 0;
        if (++steps > 30)
            break;
    }
    return 1;
}

CHECKED_READ(kind)
CHECKED_READ(number)
CHECKED_READ(reg)
CHECKED_READ(uses)
CHECKED_READ(regs)
CHECKED_READ(next)
CHECKED_READ(src)
CHECKED_READ(dst)

static __forceinline unsigned RegNumber(Tuple *t)
{
    unsigned regNumber = t->reg->number;
    __assume(t != 0);
    return regNumber;
}

// No local for the size: one is widened to 32 bits, and the original keeps the 16-bit value.
static __forceinline unsigned short SizeOf(Tuple *t)
{
    return t->type.Size();
}


// Two returns keep the masks as values.
static __forceinline int LeafKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int MemRefKind(unsigned char kind)
{
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int OperandKind(unsigned char kind)
{
    int mask = (1 << kind) & 0x7e;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsReg(Tuple *t)
{
    return Read_kind(t) == 1 && Read_reg(t) && Read_reg(t)->kind == 1;
}

static __forceinline bool IsFixedReg(Tuple *t)
{
    return Read_kind(t) == 1 && Read_reg(t) && Read_reg(t)->kind == 1 && (RegAttrib[Read_reg(t)->number] & 4);
}

static __forceinline bool CanHoist(Tuple *t)
{
    return (LeafKind(Read_kind(t)) || MemRefKind(Read_kind(t))) && !IsFixedReg(t) && t->def && IsReg(t);
}

static __forceinline unsigned UseCount(Tuple *leaf)
{
    unsigned number = leaf->ssa;
    return Read_uses(&tls_140)[number].count;
}

static __forceinline unsigned FlagUses(Tuple *instr)
{
    Tuple *flags = Tuple::FindDstRegInterf(instr, &tls_140.regs[0x161]);
    return UseCount(flags);
}

// @ 0x1021f1b0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,164,165,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,161,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,160,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127,128,129,130,131,133,134,135,136,137,142,143,144,145,146,147,148,149,154,155,156,157,158,159,138,139,140,141,150,151,152,153,162,42,163,132,43; reg k0 eax; prio _ea$1 first; reg _regNumber$1 ecx; prio t2433 first; prio t2422 first; reg t2431 eax; swap 508; frame align pad; corder @27 < _adjustIndex$1 < _doubled$1 < _shift$1 < _out$1 < tv2493 < _adjustBoth$1 < _outerEa$1; swap 465
int PpSsaHoistAddImmed(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    int outerEa = 0;
    long delta = 0;
    tagSYM *symbol = 0;
    int adjustBoth = 0;
    int adjustIndex = 0;
    switch (t->opcode) {
    case 3:
        if (KindOf(NextOf(src)) == 7)
            delta = ValueOf(NextOf(src));
        else if (KindOf(NextOf(src)) == 3)
            symbol = NextOf(src)->sym;
        else
            return 0;
        break;
    case 0x75: delta = -1; break;
    case 0xf7: delta = 1; break;
    case 0x114:
        if (src->kind != 5 || src->opcode != 0x4fe)
            return 0;
        delta = src->offset;
        if (!delta && !src->symbol)
            return 0;
        symbol = src->symbol;
        outerEa = 1;
        if (!CanHoist(src->src))
            return 0;
        break;
    case 0x29e:
        if (KindOf(NextOf(src)) != 7)
            return 0;
        delta = NegatedValueOf(NextOf(src));
        break;
    default:
        return 0;
    }

    if (!outerEa) {
        if (!CanHoist(src))
            return 0;
        Tuple *dst = t->dst;
        if (!IsReg(dst))
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ssapeepscommon.c", 0x168b);
        if (dst->reg != src->reg)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ssapeepscommon.c", 0x168c);
    }
    if (t->dst->reg->number == 5)
        return 0;
    if (!outerEa && FlagUses(t))
        return 0;
    Tuple *use = outerEa ? src->src->def : src->def;
    if (UseCount(use) > 1)
        return 0;
    Tuple *prev = use->def;
    if (prev->opcode == 0x114) {
        Tuple *ea = prev->src;
        if (ea->kind != 5 || !ea->src || !ea->dst || ea->offset || ea->symbol)
            return 0;
        if (SizeOf(prev) < SizeOf(t))
            return 0;
        unsigned shift = ea->scale;
        int doubled;
        int forwardBase;
        int reuseIndex;
        if (!shift && IsReg(ea->src) && KindOf(ea->dst) == 1 && ea->dst->reg && ea->dst->reg->kind == 1 &&
            RegNumber(ea->src) == RegNumber(ea->dst)) {
            if (!PpCanPropagateForward(ea->src, prev, t))
                return 0;
            doubled = 1;
        } else {
            doubled = 0;
            if (outerEa) {
                if (t->src->src->type.Size() != ea->src->type.Size())
                    return 0;
            } else if (SizeOf(ea->src) != SizeOf(t)) {
                return 0;
            }
            if (!symbol && shift) {
                if (Read_dst(prev)->reg != ea->dst->reg && !PpSsaOperandTupleIsLive(prev, ea->dst))
                    reuseIndex = 1;
                else
                    reuseIndex = 0;
                if (Read_dst(ea)->reg == Read_src(ea)->reg)
                    adjustBoth = delta % ((1 << shift) + 1) == 0;
                if (prev->dst->reg != ea->src->reg || reuseIndex)
                    adjustIndex = delta % (1 << shift) == 0;
            }
            if (PpCanPropagateForward(ea->src, prev, t)) {
                forwardBase = 1;
            } else {
                if (ea->scale || !PpCanPropagateForward(ea->dst, prev, t))
                    return 0;
                forwardBase = 0;
            }
        }
        if (t->opcode == 3 || t->opcode == 0x29e)
            Tuple::RemoveSrc(t, t->src->next);
        SsaRemoveAllUses(prev);
        SsaRemoveAllUses(t);
        if (doubled) {
            t->opcode = 0x114;
            Tuple *sum = Tuple::MakeEa(0x501, ea->type, symbol, delta, 0, ea->dst);
            sum->scale = 1;
            Tuple::ReplaceSrc(t, t->src, sum);
            Tuple::Remove(prev, 1);
        } else if (!adjustIndex && !adjustBoth) {
            if (!outerEa)
                t->opcode = 3;
            Tuple *replacement;
            if (forwardBase) {
                if (outerEa) {
                    Tuple *sum = Tuple::MakeEa(0x4ff, Read_src(t)->type, 0, 0, t->src->src, ea->src);
                    Tuple::ReplaceSrc(t, t->src, sum);
                } else {
                    Tuple::AppendSrc(t, ea->src);
                }
                if (!ea->scale) {
                    replacement = Tuple::MakeEa(0x4fe, ea->type, symbol, delta, ea->dst, 0);
                } else {
                    replacement = Tuple::MakeEa(0x501, ea->type, symbol, delta, 0, ea->dst);
                    replacement->scale = ScaleOf(ea);
                }
            } else {
                if (outerEa) {
                    Tuple *sum = Tuple::MakeEa(0x4ff, t->src->type, 0, 0, t->src->src, ea->dst);
                    Tuple::ReplaceSrc(t, t->src, sum);
                } else {
                    Tuple::AppendSrc(t, ea->dst);
                }
                replacement = Tuple::MakeEa(0x4fe, ea->type, symbol, delta, ea->src, 0);
            }
            Tuple::ReplaceSrc(prev, ea, replacement);
            SsaAddAllUses(prev);
        } else {
            int extra;
            if (adjustBoth)
                extra = 1;
            else
                extra = 0;
            long displacement = delta / ((1 << ea->scale) + extra);
            TupleType type = ea->dst->type;
            Tuple *add;
            if (reuseIndex && (adjustBoth || ea->dst->reg != ea->src->reg)) {
                Tuple *address = Tuple::MakeEa(0x4fe, type, 0, displacement, ea->dst, 0);
                add = Tuple::MakeUnary(0x114, type, Read_dst(ea)->def, address, Tuple::InsertBefore, prev);
            } else {
                Tuple *address = Tuple::MakeEa(0x4fe, type, 0, displacement, ea->dst, 0);
                add = Tuple::MakeUnary(0x114, type, prev->dst, address, Tuple::InsertBefore, prev);
            }
            add->dst->ssa = SsaAddForwardEdge();
            add->dst->def = add;
            add->field_2c = prev->field_2c;
            SsaAddAllUses(add);
            Tuple *sum = Tuple::MakeEa(0x4ff, type, 0, 0, adjustBoth ? add->dst : ea->src, add->dst);
            sum->scale = ScaleOf(ea);
            Tuple::ReplaceSrc(prev, ea, sum);
            DstOf(sum)->ssaKind = 0;
            DstOf(sum)->ssa = 0;
            DstOf(sum)->def = Read_dst(add);
            if (adjustBoth) {
                SrcOf(sum)->ssaKind = 0;
                SrcOf(sum)->ssa = 0;
                SrcOf(sum)->def = Read_dst(add);
            }
            SsaAddAllUses(prev);
            t->opcode = 0x13b;
            Tuple *flags = Tuple::FindDstRegInterf(t, &tls_140.regs[0x161]);
            if (flags)
                Tuple::RemoveDst(t, flags);
            if (outerEa) {
                Tuple *copy = Tuple::Copy(t->src->src, MP_DEFAULT);
                SzoRetypeLeaf(copy, Read_dst(t)->type, 0);
                Tuple::ReplaceSrc(t, t->src, copy);
            }
        }
    } else {
        if (prev->opcode != 3)
            return 0;
        Tuple *left = prev->src;
        Tuple *right = left->next;
        if (!IsReg(left))
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ssapeepscommon.c", 0x178c);
        if (left->reg->number != use->reg->number)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ssapeepscommon.c", 0x178d);
        if (outerEa) {
            if (right->kind != 1 || src->src->type.Size() != right->type.Size())
                return 0;
        } else {
            unsigned char kind = KindOf(right);
            if (kind != 1 && !OperandKind(kind))
                return 0;
            if (src->type.Size() != right->type.Size())
                return 0;
        }
        if (!PpCanPropagateForward(right, prev, t) || FlagUses(prev))
            return 0;
        SsaRemoveAllUses(prev);
        SsaRemoveAllUses(t);
        switch (t->opcode) {
        case 3: case 0x29e: {
            Tuple *a = prev->src->next;
            Tuple *b = t->src->next;
            Tuple::UnlinkSrc(prev, a);
            Tuple::UnlinkSrc(t, b);
            Tuple::AppendSrc(prev, b);
            Tuple::AppendSrc(t, a);
            break;
        }
        case 0x75: case 0xf7: {
            Tuple *a = prev->src->next;
            Tuple::UnlinkSrc(prev, a);
            Tuple::AppendSrc(t, a);
            break;
        }
        case 0x114: {
            Tuple *sum = Tuple::MakeEa(0x4ff, t->src->type, 0, 0, SrcOf(t->src), prev->src->next);
            Tuple::ReplaceSrc(t, t->src, sum);
            if (!symbol) {
                Tuple *imm = Tuple::MakeIntConst(prev->type, delta);
                Tuple::ReplaceSrc(prev, prev->src->next, imm);
            } else {
                Tuple *addr = Tuple::MakeEa(0x4fe, prev->type, symbol, delta, prev->src, 0);
                Tuple::RemoveSrc(prev, prev->src->next);
                Tuple::ReplaceSrc(prev, prev->src, addr);
                prev->opcode = 0x114;
            }
            break;
        }
        }
        if (t->opcode != 0x114) {
            unsigned long op = t->opcode;
            if (HasVex(tls_140.options) && op >= 1 && op <= 0x4f4)
                op = Vex_Opcodes[op];
            prev->opcode = op;
            t->opcode = 3;
            Tuple *flags = Tuple::FindDstRegInterf(t, &tls_140.regs[0x161]);
            flags->reg = &Read_regs(&tls_140)[0x161];
        }
        SsaAddAllUses(prev);
    }
    SsaAddAllUses(t);
    *out = t;
    return 1;
}

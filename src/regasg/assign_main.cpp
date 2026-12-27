// build: ltcg /Ob1 /Zc:wchar_t-
// The old allocator's main entry point, choosing a physical register for a value.
#include "tuple.h"

enum { RegCount = 0x160, LastUse = 0x4000 };
typedef unsigned __int64 BitWord;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
};
struct tagSYM {
    char pad_0[8];
    unsigned char kind, flags;
    char pad_a[2];
    tagSYM *base, *nextAlias;
    char pad_14[4];
    int field_18;
    char pad_1c[4];
    unsigned long number;
    int size, offset;
    char pad_2c[8];
    tagSYM *preferred;
    char pad_38[4];
    int field_3c;
    char pad_40[0x24];
};


struct RegState {
    char pad_0[0xdd08];
    int speed;
    char pad_dd0c[0x108f4 - 0xdd0c];
    tagSYM *regmap[RegCount];
    tagBV *conflicts[RegCount];
    tagSYM *physical;
    char pad_113f8[0x11608 - 0x113f8];
    unsigned enabled[17];
};
__declspec(thread) RegState tls_0;
extern const unsigned long RegAttrib[];
void __declspec(noreturn) __fastcall assert(const unsigned short *, int);
extern const BitWord BIT_masks[];
tagSYM *RegAssigned(unsigned long, tagSYM *);
void RegSpill(unsigned long, Tuple *, Tuple *);

// As in peeps/storedst.cpp, the link drops the unused second argument.
extern const TupleType g_103e7370, g_103e736c, g_103e7368;
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

static bool CopyOperandType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368))
        return true;
    unsigned kind = type.BaseType();
    return kind >= 12 && kind <= 14 && (type.bits & 0xfff) <= 16;
}

__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x32b: case 0x344: case 0x345:
        return 1;
    case 0x151: case 0x33c:
        if (!CopyOperandType(t->src->type) || !CopyOperandType(t->dst->type))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        return (t->type.bits & 0xfff) < 16;
    default:
        return 0;
    }
}


__declspec(noinline) Tuple *Tuple::FindNextInstrBB(Tuple *t)
{
    for (t = t->next; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR)
            return t;
        if (t->kind == KIND_BLOCK)
            break;
    }
    return 0;
}

// As in regasg/build.cpp: the members of an operand are read through accessors with an assertion in them (`__assume` in a
// release build), and so its register is loaded again for a second use.
static __forceinline tagSYM *regOf(Tuple *opr)
{
    __assume(opr->kind == KIND_REG);
    return opr->reg;
}

static __forceinline TupleType &typeOf(Tuple *opr)
{
    __assume(opr->kind != KIND_BLOCK);
    return opr->type;
}

static __forceinline unsigned char kindOf(Tuple *opr)
{
    __assume(opr != 0);
    return opr->kind;
}

static __forceinline Tuple *srcOf(Tuple *t)
{
    __assume(t != 0);
    return t->src;
}

static __forceinline Tuple *dstOf(Tuple *t)
{
    __assume(t != 0);
    return t->dst;
}

// The kind read through a function of its own, as in regasg/build.cpp.
static __forceinline unsigned char plainKindOf(Tuple *opr) { return opr->kind; }
static __forceinline bool isReg(Tuple *opr) { return plainKindOf(opr) == KIND_REG; }

// The three searches below are the ones of bitvect/sets.cpp, tuple/register_search.cpp and regasg/physuse.cpp. They stand
// here so that the link sees what they leave alone: the spill search tests sym->flags once, before its loop.
__declspec(noinline) unsigned char SbvTestBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = bv->head;
    unsigned long first = bit & ~63;
    while (node && node->firstBit < first)
        node = node->next;
    if (!node || node->firstBit != first)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline bool overlaps(tagSYM *a, tagSYM *b)
{
    return a->offset < b->offset + b->size && b->offset < a->offset + a->size;
}

__declspec(noinline) Tuple *Tuple::FindDstRegInterf(Tuple *t, tagSYM *sym)
{
    tagSYM *base = sym->base;
    for (Tuple *d = t->dst; d; d = d->next) {
        if (d->kind == KIND_REG) {
            tagSYM *reg = d->reg;
            if (reg && reg->base == base && (reg == sym || overlaps(reg, sym)))
                return d;
        } else if (d->kind == 10 && SbvTestBit((tagBV *)d->field_24, base->number)) {
            return d;
        }
    }
    return 0;
}

__declspec(noinline) int RegFindPhysRegUse(Tuple *t, unsigned long reg, Tuple **out)
{
    int count = 0;
    tagSYM *sym = tls_0.regmap[reg];
    tagSYM *base = sym->base;
    Tuple *p = t->next;
    while (p->kind != KIND_BLOCK) {
        ++count;
        if (p->flags & TUPLE_IS_INSTR) {
            Tuple *u;
            for (u = p->src; u; u = u->next)
                if (u->kind == KIND_REG && u->reg->base == base && (u->reg == sym || overlaps(sym, u->reg)))
                    break;
            if (u)
                break;
        }
        p = p->next;
    }
    if (p->kind == KIND_BLOCK)
        ++count;
    *out = p;
    return count;
}

static __forceinline bool isByte(tagSYM *s)
{
    return (s->flags & 0x80) != 0;
}

static __forceinline bool usable(tagSYM *s, unsigned long r)
{
    return !isByte(s) || r < 6;
}

// @ 0x101e2a90 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,54,53,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80; reg _choice$1 ecx
tagSYM *__fastcall RegAssign(Tuple *dst, Tuple *t)
{
    tagSYM *sym = regOf(dst);
    unsigned long n = sym->number;
    if (!sym->preferred && MscIsTupCopy(t, 0) && isReg(t->src) &&
        !(RegAttrib[regOf(t->src)->base->base->number] & 2) &&
        typeOf(t->dst).IsCompatibleWith(typeOf(srcOf(t))))
        sym->preferred = regOf(t->src)->base;
    if (!sym->preferred && t->opcode == 0x114 && kindOf(t->src) == 5 && srcOf(t->src) && !t->src->indirectSym &&
        (!dstOf(t->src) || (!(t->src->operandFlags & 15) && !t->src->field_38)))
        sym->preferred = regOf(srcOf(t->src));

    if (sym->preferred) {
        unsigned long r = sym->preferred->number;
        if (!tls_0.regmap[r] && usable(sym, r) && (r > 16 || tls_0.enabled[r]) &&
            !SbvTestBit(tls_0.conflicts[r], n))
            return RegAssigned(r, sym);
        if (usable(sym, r) && MscIsTupCopy(t, 0) && dst->sym->kind == 3 &&
            dst->sym->field_18 && sym->kind == 3) {
            Tuple *src = t->src;
            if (isReg(src) && regOf(src)->kind == 1 && sym->preferred == regOf(src)->base) {
                Tuple *use;
                Tuple *next = Tuple::FindUse(t, &use);
                if (next == Tuple::FindNextInstrBB(t)) {
                    for (Tuple *s = next->src; s; s = s->next)
                        if (isReg(s) && regOf(s)->kind == 1 && regOf(src) == regOf(s) &&
                            (s->operandFlags & LastUse))
                            return RegAssigned(r, sym);
                }
            }
        }
    }

    // As in RegFindAssignedReg the register order table starts at zero in this unused allocator.
    unsigned long *order = 0;
    if (tls_0.speed) {
        unsigned long *p = order;
        do {
            unsigned long r = *p;
            if (!r || r >= 4)
                break;
            ++p;
            if (r >= RegCount)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\regasg.c", 0x26e);
            if (!tls_0.regmap[r] && usable(sym, r) && !SbvTestBit(tls_0.conflicts[r], n))
                return RegAssigned(r, sym);
        } while (p);
    }
    for (unsigned long *p = order; *p;) {
        unsigned long r = *p++;
        if (!tls_0.regmap[r] && usable(sym, r) && !SbvTestBit(tls_0.conflicts[r], n))
            return RegAssigned(r, sym);
    }
    for (unsigned long *p = order; *p;) {
        unsigned long r = *p++;
        if (!tls_0.regmap[r] && usable(sym, r) && !Tuple::FindDstRegInterf(t, &tls_0.physical[r]))
            return RegAssigned(r, sym);
    }

    // Prefer spilling the register with the most distant next use.
    Tuple *stop = 0;
    int furthest = 0;
    unsigned long choice;                               // not set when no register of the order qualifies
    Tuple *use;
    for (unsigned long *p = order; *p;) {
        unsigned long r = *p++;
        if (!usable(sym, r))
            continue;
        if (!Tuple::FindDstRegInterf(t, &tls_0.physical[r])) {
            int count = RegFindPhysRegUse(t, r, &use);
            if (count > furthest) {
                furthest = count;
                choice = r;
                stop = use;
                if (kindOf(stop) == KIND_BLOCK)
                    break;
            }
        }
    }
    RegSpill(choice, t, stop);
    return RegAssigned(choice, sym);
}

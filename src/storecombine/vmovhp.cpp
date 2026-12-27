// build: ltcg
// storecombine.obj: two halves of a vector moved one after the other (VMOVLP and VMOVHP) become one unaligned move.
#include "accessors.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

CHECKED_READ(kind)
CHECKED_READ(regSym)
CHECKED_READ(dst)
CHECKED_READ(bits)
CHECKED_READ(uses)

extern const unsigned long RegAttrib[];

class TupleType {
public:
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType &operator=(const TupleType &other) { bits = other.bits; return *this; }
    static bool EquivType(const TupleType &, const TupleType &);
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    unsigned bits;
};

// The symbol of an operand.
struct RegSym {
    char field_0[8];
    unsigned char kind;             // 0x08: 1 for a register
    char field_9[0x17];
    int reg;                        // 0x20, an index into RegAttrib
    int field_24;
    long offset;                    // 0x28
};

class Tuple {
public:
    static void RemoveDst(Tuple *t, Tuple *op);
    static Tuple *AppendDst(Tuple *t, Tuple *op);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);

    void *vtable;
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    char field_d[3];
    TupleType type;                 // 0x10
    unsigned bits;                  // 0x14: an SSA definition's number in the bits above the low two
    Tuple *prev;                    // 0x18: for an operand, its definition
    char field_1c[8];
    RegSym *sym;                    // 0x24
    RegSym *regSym;                 // 0x28
    union {
        int field_2c;
        RegSym *indirectSym;        // of an indirection
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    long displacement;              // 0x38, of an indirection
};

struct SsaUse {
    void *sym;
    Tuple *use;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};
struct SsaTls {
    char field_0[0x114c4];
    SsaDefUses *uses;               // 0x114cc of the thread's block, by the number of the definition
};
struct ThreadBlock {
    char field_0[8];
    SsaTls state;                   // 0x08
};
__declspec(thread) ThreadBlock tls_0;

extern const TupleType g_103fa2b4;                // 32 bytes of float
extern TupleType g_103fa2f8;
extern TupleType g_103fa2f4;    // the packed types of a whole vector: float, double

Tuple *PpSsaFindDef(Tuple *t, Tuple **def);
int PpSsaIsMemLeaf(Tuple *t, long *offset);
int PpSsaAreMemsCompatible(Tuple *a, Tuple *b, long distance);
Tuple *PpSsaDefInRange(Tuple *from, Tuple *to, Tuple *op);
Tuple *PpSsaUseInRange(Tuple *from, Tuple *to, Tuple *op);
int PpSsaTup1Dominates2(Tuple *a, Tuple *b);
Tuple *PpSsaCreatePackedMemLeafHelper(Tuple *leaf, TupleType type);
void PpSsaTupRemoveSrc(Tuple *t, Tuple *op);
void PpSsaTupAppendSrc(Tuple *t, Tuple *op);
void PpSsaTupRemove(Tuple *t);
void SsaRemoveAllUses(Tuple *t);
void SsaAddAllUses(Tuple *t);
unsigned long MapOpcode(unsigned long opcode);

static __forceinline bool IsRegister(Tuple *t)
{
    return Read_kind(t) == 1 && Read_regSym(t) && t->regSym->kind == 1;
}

// The mask is kept in a local, or the test of it becomes a `test`.
static __forceinline int KindMask(Tuple *t, int kinds)
{
    int mask = (1 << Read_kind(t)) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// A register or memory operand that a peephole may rewrite, and with a definition link.
static __forceinline bool CanRewrite(Tuple *t)
{
    if (!KindMask(t, 6) && !KindMask(t, 0x60))
        return false;
    if (IsRegister(t) && (RegAttrib[t->regSym->reg] & 4))
        return false;
    if (!t->prev)
        return false;
    return true;
}

static __forceinline bool IsPackedFloat(const TupleType &type)
{
    return TupleType::EquivType(type, g_103fa2b4) || ((type.bits & 0x1f000) == 0xc000 && type.Size() <= 0x10);
}

static __forceinline bool IsLowHalfLoad(Tuple *t)
{
    return t->opcode == 0x335 || t->opcode == 0x333;
}

// The uses of a definition. The original reads the number and the table again for each member, in a loop that writes
// nothing; the barrier keeps those reads.
static __forceinline SsaDefUses &UsesOf(Tuple *def)
{
    _ReadWriteBarrier();
    return tls_0.state.uses[def->bits >> 2];
}

// The real body (its own copy: src/ssapeepscommon/definitions.cpp): the link knew that it stores to *link alone.
__declspec(noinline) Tuple *PpSsaFindDef(Tuple *t, Tuple **link)
{
    Tuple *def = t->prev;
    *link = def;
    if (def) {
        int tag = def->bits & 3;
        __assume(tag <= 3);
        if ((unsigned char)tag == 2)
            return def->prev;
    }
    return 0;
}

// Likewise (its own copy: src/storecombine/compatible.cpp): the address of the offset does not stay behind.
static __forceinline int HasDefinition(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (!KindMask(leaf, 6) && !KindMask(leaf, 0x60))
        return 0;
    if (kind == 1 && leaf->regSym && leaf->regSym->kind == 1 && (RegAttrib[leaf->regSym->reg] & 4))
        return 0;
    return leaf->prev != 0;
}

__declspec(noinline) int PpSsaIsMemLeaf(Tuple *leaf, long *offset)
{
    unsigned char kind = leaf->kind;
    if (!KindMask(leaf, 0xffe))
        return 0;
    if (kind != 6) {
        if (kind != 2 || HasDefinition(leaf))
            return 0;
    }
    if (offset) {
        if (kind == 6)
            *offset = leaf->displacement + (leaf->indirectSym ? leaf->indirectSym->offset : 0);
        else
            *offset = leaf->sym->offset;
    }
    return 1;
}

// @ 0x10220500 forced prio _dst$1 first; speed off; counts entry=0 bi@189.0=0:0:0 fill; cse L34#2 off; cse L36#13 off; swap 182; cse L46#2 off; cse L46#9 off; cse L46#11 off; cse L46#13 off; cse L46#14 off; cse L46#6 off; cse L46#8 off; reg t1034 ecx
int PpSsaVMOVHP(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    Tuple *dst = Read_dst(t);
    if (!KindMask(src, 6) && !KindMask(src, 0x60))
        return 0;
    if (IsRegister(src) && (RegAttrib[src->regSym->reg] & 4))
        return 0;
    Tuple *link = src->prev;
    if (!link)
        return 0;
    if (!IsRegister(src))
        return 0;

    Tuple *first;
    Tuple *second;
    long offset;
    long otherOffset;
    if (Read_kind(dst) != 6 && Read_kind(dst) != 2) {
        // A load: the low half is set by the definition of the source, or by the only use of the destination.
        if (!CanRewrite(dst))
            return 0;
        if (!IsRegister(dst))
            return 0;
        Tuple *def;
        Tuple *other = PpSsaFindDef(src, &def);
        if (IsLowHalfLoad(other)) {
            SsaTls *tls = &tls_0.state;
            __assume(tls != 0);
            if (tls->uses[other->dst->bits >> 2].count != 1)
                return 0;
            first = other;
            second = t;
        } else {
            if (tls_0.state.uses[t->dst->bits >> 2].count != 1)
                return 0;
            other = tls_0.state.uses[t->dst->bits >> 2].list->use;
            if (!IsLowHalfLoad(other))
                return 0;
            first = t;
            second = other;
        }
        if (t->field_2c != other->field_2c)
            return 0;
        if (PpSsaIsMemLeaf(t->src->next, &offset) && PpSsaIsMemLeaf(other->src->next, &otherOffset)
            && offset - otherOffset == 8 && PpSsaAreMemsCompatible(other->src->next, t->src->next, 0)
            && !PpSsaDefInRange(first->next, second->prev, first->src->next)) {
            Tuple *leaf = PpSsaCreatePackedMemLeafHelper(other->src->next, other->type);
            PpSsaTupRemoveSrc(second, second->src);
            PpSsaTupRemoveSrc(second, second->src);
            PpSsaTupAppendSrc(second, leaf);
            unsigned long opcode;
            if (IsPackedFloat(other->type))
                opcode = 0x345;
            else
                opcode = 0x344;
            second->opcode = MapOpcode(opcode);
        } else {
            PpSsaTupRemoveSrc(first, first->src);
            first->opcode = MapOpcode(0x329);
        }
        *out = second->next;
        return 1;
    }

    // A store: look for the low half's among the other uses of the source.
    if (dst->next)
        return 0;
    Tuple *use;
    unsigned i = 0;
    while (true) {
        if (i >= UsesOf(link).count)
            return 0;
        use = UsesOf(link).list[i].use;
        if (use->opcode == 0x332 || use->opcode == 0x334)
            break;
        ++i;
    }
    if (t->field_2c != use->field_2c)
        return 0;
    if (PpSsaTup1Dominates2(t, use)) {
        first = t;
        second = use;
    } else {
        first = use;
        second = t;
    }
    if (!PpSsaIsMemLeaf(dst, &offset) || !PpSsaIsMemLeaf(use->dst, &otherOffset))
        return 0;
    if (offset - otherOffset != 8)
        return 0;
    if (!PpSsaAreMemsCompatible(use->dst, Read_dst(t), 0))
        return 0;
    if (PpSsaDefInRange(first->next, second->prev, first->dst))
        return 0;
    if (PpSsaUseInRange(first->next, second->prev, first->dst))
        return 0;
    TupleType packed = IsPackedFloat(use->type) ? g_103fa2f4 : g_103fa2f8;
    Tuple *leaf = PpSsaCreatePackedMemLeafHelper(use->dst, packed);
    SsaRemoveAllUses(second);
    Tuple::RemoveDst(second, second->dst);
    Tuple::AppendDst(second, leaf);
    SsaAddAllUses(second);
    second->type = packed;
    Tuple::ChangeLeafType(second->src, packed);
    unsigned long opcode;
    if (IsPackedFloat(use->type))
        opcode = 0x345;
    else
        opcode = 0x344;
    second->opcode = MapOpcode(opcode);
    PpSsaTupRemove(first);
    *out = second->next;
    return 1;
}

// misc.obj: the peephole for a locked read-modify-write whose old value is only compared.

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM;

class Tuple {
public:
    void *vtable;                       // 0x00
    Tuple *next;                        // 0x04
    unsigned long opcode;               // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d: 1: an instruction
    unsigned char field_e;
    unsigned char condition : 5;        // 0x0f
    TupleType type;                     // 0x10
    int field_14;
    Tuple *prev;                        // 0x18
    unsigned operandFlags;              // 0x1c
    unsigned short line, field_22;      // 0x20
    tagSYM *sym;                        // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
    int field_38;
    union { Tuple *condSetters; unsigned char setCondition; };      // 0x3c
    int field_40[2];
    unsigned short intrinsic;           // 0x48

    static Tuple *FindUse(Tuple *t, Tuple **out);
    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static void RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *PrependSrc(Tuple *t, Tuple *a);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static void Remove(Tuple *t);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *definition;                  // 0x18: when there is only one
};

struct tagBLOCK;
struct tagFUNC;

extern TupleType g_103e817c;
int ItfPartialInterf(Tuple *a, Tuple *b);
int ItfKilledInRange(Tuple *first, Tuple *last, Tuple *leaf);
Tuple *SzoRetypeLeaf(Tuple *leaf, TupleType type, int);

enum { OPASSIGN = 0x510, OPCMP = 0x53d, OPSETCC = 0x552 };

// Fields read through accessors with an assertion: the original reads each where it is used, into a register.
static __forceinline tagSYM *SymOf(Tuple *t) { __assume(t != 0); return t->sym; }
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The mask stays in a local: the original keeps it with an `and`.
static __forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << KindOf(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsConditional(Tuple *t)
{
    return KindOf(t) == 0x11 && (t->condSetters || t->opcode == 0x54d ||
           t->opcode > 0x5bb && t->opcode < 0x71d && t->opcode != 0x627 && t->opcode != 0x63f &&
               t->opcode != 0x6ae && t->opcode != 0x6af);
}

static __forceinline unsigned char GetCondition(Tuple *t)
{
    return t->opcode == OPSETCC ? t->setCondition : t->condition;
}

// @ 0x101a9410 open 95% regalloc: the source is right but for one copy: the original reads the kind of the destination into al, compares it with 0xb and copies it to cl for the shift; ours uses cl for both (tried: the kind as a local, a parameter, a wider type, assumptions on it, copyprop off at L11#29). With speed off; counts entry=1000 bi@137.0=0:0:0 fill; spill k0; reg i ebx; prio i 20; reg t#1 ebx; reg t#2 edi; reg copy ebx; corder copy < leaf < other < result < intrinsic everything else but the block order agrees
int MscLockXorPeep(tagFUNC *, tagBLOCK *, Tuple *t, Tuple **out)
{
    int intrinsic;
    switch (t->intrinsic) {
    case 0x69e: intrinsic = 0x6a3; break;
    case 0x69a: intrinsic = 0x6a2; break;
    case 0x346: intrinsic = 0x61d; break;
    case 0x345: intrinsic = 0x61c; break;
    default: return 0;
    }
    Tuple *dst = t->dst;
    if (!dst || KindOf(dst) == 0xb || !IsSymLeaf(dst) || !SymOf(dst)->definition)
        return 0;
    Tuple *result;
    Tuple *compare = Tuple::FindUse(t, &result);
    if (!compare)
        return 0;
    Tuple *copy = 0;
    if (compare->opcode == OPASSIGN) {
        copy = compare;
        if (!IsSymLeaf(copy->dst) || !SymOf(copy->dst)->definition)
            return 0;
        compare = Tuple::FindUseSym(copy, SymOf(copy->dst), &result);
        if (!compare)
            return 0;
    }
    if (compare->opcode != OPCMP)
        return 0;
    if (!result || (result->operandFlags & 0x80))
        return 0;
    Tuple *other = compare->src;
    if (other == result)
        other = other->next;
    Tuple *first = t->src->sym->definition->src;
    Tuple *leaf = t->src->next->sym->definition->src;
    if (Tuple::CmpLeafs(other, first) && Tuple::CmpLeafs(other, leaf))
        return 0;
    Tuple *user = Tuple::FindUse(compare, &leaf);
    if (!user)
        return 0;
    if (user->opcode != OPSETCC && !IsConditional(user))
        return 0;
    unsigned char condition = GetCondition(user);
    if (condition != 1 && condition != 2)
        return 0;
    for (Tuple *i = t; i != user->next; i = i->next) {
        if (i->kind == 0x19)
            return 0;
        if (i->flags & 1) {
            for (leaf = i->dst; leaf; leaf = leaf->next)
                if (ItfPartialInterf(leaf, other))
                    return 0;
        }
    }
    if (copy && ItfKilledInRange(copy->next, user, result))
        return 0;
    t->intrinsic = intrinsic;
    Tuple::RemoveSrc(compare, compare->src->next);
    Tuple::RemoveSrc(compare, compare->src);
    SzoRetypeLeaf(t->dst, g_103e817c, 0);
    compare->type = g_103e817c;
    Tuple::PrependSrc(compare, Tuple::MakeIntConst(g_103e817c, 0));
    Tuple::PrependSrc(compare, t->dst);
    if (copy)
        Tuple::Remove(copy);
    *out = t;
    return 1;
}

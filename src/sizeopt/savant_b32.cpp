// Late size optimisation over leaves and instructions: whether a leaf can change to a size of n bytes, and whether an
// instruction can.
#include "tuple.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

#pragma pack(push, 1)
struct tagSYM {
    int field_0;                    // 0x00
    tagSYM *field_4;                // 0x04, in a base symbol: what it was made from
    unsigned char kind;             // 0x08
    unsigned char field_9;          // 0x09, flags
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                   // 0x0c
    int field_10;
    int field_14;
    union { Tuple *definition; unsigned alignMask; };   // 0x18
    int field_1c;                   // 0x1c
    int field_20;
    int size;                       // 0x24
    int offset;                     // 0x28, in the base symbol
    int field_2c;
    int field_30;
    int field_34;                   // 0x34
    unsigned char field_38;         // 0x38
    unsigned char highGarbage;      // 0x39: how many high bits nobody needs
    unsigned char field_3a;         // 0x3a
    union {
        struct { unsigned storage : 5; unsigned access : 4; unsigned : 23; };   // 0x3b
        unsigned field_3b;
    };
};
#pragma pack(pop)

struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned flags;                 // 0x398
};

extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_dcdc;
extern __declspec(thread) int tls_11698;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) tagGLOBALSTATE *tls_850;

static __forceinline int IsSymbolOperand(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsSymbolKind(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned short Size(Tuple *t)
{
    _ReadWriteBarrier();
    unsigned short bits = (unsigned short)t->type.bits;
    _ReadWriteBarrier();
    return bits & 0xfff;
}

static __forceinline unsigned char Kind(Tuple *t)
{
    _ReadWriteBarrier();
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}

static __forceinline Tuple *Next(Tuple *t)
{
    _ReadWriteBarrier();
    return t->next;
}

static __forceinline tagSYM *Sym(Tuple *t)
{
    __assume(t != 0);
    return t->sym;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind < 32);
    return kind;
}

// The base symbol of a symbol operand, or null.
static __forceinline tagSYM *BaseSym(Tuple *t)
{
    if (IsSymbolKind(Kind(t)) && t->sym)
        return t->sym->base;
    return 0;
}

static __forceinline unsigned Storage(tagSYM *sym)
{
    unsigned v = sym->storage;
    __assume(sym != 0);
    return v;
}

static __forceinline unsigned Access(tagSYM *sym)
{
    unsigned v = sym->access;
    __assume(sym != 0);
    return v;
}

static __forceinline Tuple *Definition(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->definition;
}

// @ 0x10144250 forced 0,20,21,22,23,30,24,25,26,31,51,57,58,33,34,35,36,37,38,39,46,50~,1,2,3,4,32,5,6,7,40,41,42,43,44,45,47,48,27,28,29,8,9,10,12,14,18,19,15,17,16/11,13,49,52,53,54,55,56; counts entry=0 bi@29.0=0:0:0 fill; speed off; reg _n$1 ebx; reg _sym$1 edx; reg _t$1 esi; reg _result$1 edi; reg s736 eax; spill s736; reg t586 eax; corder _limit$1$3620 < _t$1$3621; tailmerge L70,L72#1 off; order 1 6 < 5
int __fastcall SzoLeafChangeable(Tuple *t, int n)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    switch (kind) {
    case 1: {
        tagSYM *sym;
        if (IsSymbolOperand(t) && (sym = t->sym)->definition && n < ((unsigned short)t->type.bits & 0xfff)) {
            // the definition's destination that overlaps the operand's symbol
            Tuple *p = Definition(sym)->dst;
            for (;; p = p->next) {
                if (!p)
                    break;
                if (IsSymbolOperand(p) && p->sym->base == sym->base) {
                    if (p->sym == sym)
                        break;
                    if (p->sym->offset < sym->size + sym->offset &&
                        sym->offset < p->sym->size + p->sym->offset)
                        break;
                }
            }
            if (Sym(p)->offset >= n)
                return 0;
        } else {
            sym = t->sym;
            if (sym && n > ((unsigned short)t->type.bits & 0xfff) && sym->kind != 3 && sym->kind != 4 && sym->kind != 5 && sym->kind != 6) {
                tagSYM *origin = sym->base->field_4;
                int limit = sym->base->size;
                if (sym->offset + n > limit) {
                    if (origin && (Access(origin) == 3 || Access(origin) == 2))
                        return 0;
                    if (tls_11698 < n)
                        return 0;
                    if (origin->alignMask & (n - 1))
                        return 0;
                }
                if (sym->offset & 3) {
                    if (limit >= 4 && (tls_dd08 || sym->offset + n > limit))
                        return 0;
                }
                if (t->operandFlags & 0x100)
                    return 0;
            }
        }
        if (tls_850->flags & 0x78000000) {
            if (((1 << KindOf(t)) & 6) && sym->definition)
                return 1;
            if (sym && (sym->field_9 & 2) && sym->offset + n > sym->base->size)
                return 0;
        }
        return 1;
    }
    case 2: {
        int result = 0;
        if ((t->opcode == 0x4fc && !tls_123f4 && !(tls_dcdc && (t->sym->field_9 & 2)) &&
            !((tls_850->flags & 0x78000000) && (t->sym->field_9 & 2)))
                ? n >= Size(t) || !(t->operandFlags & 0x100)
                : n <= Size(t) && !(t->operandFlags & 0x100)) {
            _ReadWriteBarrier();
            result = 1;
        }
        return result;
    }
    case 6:
        if (n > Size(t))
            return 0;
        if (t->operandFlags & 0x100)
            return 0;
        // fall through
    case 7:
        return 1;
    }
    return 0;
}

// @ 0x10144020 forced 0,2,3,5,6,7,8,9,41,42,43,4,16,20,21,22,23,24,25,10,11,12,14,15,26,27,28,35,36,37,38,39,40,17,18,19,29,30,31,1,13/32,33,34; reg t452 eax; reg t424 ecx; reg t458 eax; reg _src$1 edx; reg _t$1 ebx; reg t435 ecx; reg t436 ecx; reg _unused$1 esi; reg _n$1 edi
int __fastcall SzoInstrChangeable(Tuple *t, int n)
{
    Tuple *dst = t->dst;
    if (!dst)
        return 0;
    int size = (unsigned short)t->type.bits & 0xfff;
    int unused = 8;
    if (n < size)
        unused -= n;
    else
        unused -= size;
    unused *= 8;
    if (!SzoLeafChangeable(dst, 4))
        return 0;
    Tuple *leaf = t->dst;
    if (IsSymbolOperand(leaf) && leaf->sym->definition) {
        if (unused > leaf->sym->highGarbage)
            return 0;
    } else {
        tagSYM *base = BaseSym(leaf);
        if (!base || base->size > 8)
            return 0;
        if (base->kind != 4 && base->kind != 3 && base->kind != 5 && base->kind != 6)
            return 0;
        tagSYM *origin = base->field_4;
        if (origin) {
            if (Storage(origin) == 6)
                return 0;
            if (origin->field_1c > leaf->sym->size)
                return 0;
        }
    }
    switch (t->opcode) {
    case 0x510:
    case 0x515:
    case 0x516:
        return SzoLeafChangeable(t->src, n) != 0;
    case 0x52c:
    case 0x52d:
    case 0x52e:
    case 0x531:
    case 0x532:
    case 0x533: {
        Tuple *src = t->src;
        return SzoLeafChangeable(src, n) && SzoLeafChangeable(src->next, n);
    }
    case 0x530: {
        Tuple *src = t->src;
        if (!SzoLeafChangeable(src, n))
            return 0;
        if (Kind(Next(src)) != 7)
            return 0;
        if (Size(t) == 8 && n <= 4 && Next(src)->field_28 > 0x1f)
            return 0;
        return 1;
    }
    case 0x534:
        return 0;
    case 0x537: {
        if (!SzoLeafChangeable(t->src, n))
            return 0;
        Tuple *src = t->src;
        if (Kind(Next(src)) != 7)
            return 0;
        if (Size(t) == 8 && n == 4 && Next(src)->field_28 > 0x1f)
            return 0;
        return t->dst->sym->highGarbage >= Next(src)->field_28 + unused;
    }
    }
    return 0;
}

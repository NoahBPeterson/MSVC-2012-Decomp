// build: ltcg
// The comparisons whose outcome is known although the operands are not both constants.

#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(next)

class TupleType {
public:
    unsigned bits;                  // 0..11: size, 12..16: base type
};
struct tagSYM {
    char pad_0[8];
    unsigned char storage;          // +8
    char pad_9[3];
    tagSYM *root;                   // +0xc
    char pad_10[0x14];
    int size;                       // +0x24
    int offset;                     // +0x28
};
struct s_realt {
    double value;
};
#pragma pack(push, 4)
class Tuple {
public:
    char pad_0[4];
    Tuple *next;                    // +4
    char pad_8[4];
    unsigned char kind;             // +0xc
    char pad_d[2];
    unsigned char condition;        // +0xf, bits 0 to 4
    TupleType type;                 // +0x10
    char pad_14[0x10];
    union {
        tagSYM *sym;                // +0x24
        char real[1];               // +0x24, of a constant of kind 8
        struct {
            char pad_24[4];
            __int64 value;          // +0x28, of a constant of kind 7
        } constant;
    };
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
    char pad_38[4];
    unsigned char intrinCondition;  // +0x3c

    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *__fastcall FindUseSym(Tuple *t, tagSYM *sym, Tuple **use);
};
#pragma pack(pop)

struct tagFUNCINFO {
    char pad_0[0x394];
    unsigned flags;                 // +0x394
};
struct ThreadBlock {
    char pad_0[8];
    struct ThreadState {
        char pad_0[0x848];
        tagFUNCINFO *module;        // +0x848
    } state;
};
__declspec(thread) ThreadBlock tls_0;

static __forceinline ThreadBlock::ThreadState *State()
{
    ThreadBlock::ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

enum FPMOperation { FPM_3 = 3 };
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);
unsigned char __fastcall GoptGetCondCode(Tuple *t);

// src/fmath/real.cpp has the function itself; its body stands here because the original passes the first two arguments
// in registers, which the compiler does when it sees the callee and all its callers. The mask is 1 for equal, 2 for
// greater, 4 for less.
extern "C" __declspec(noinline) int __cdecl _FMcompare(unsigned short mask, const s_realt *a, const s_realt *b)
{
    volatile double x = a->value, y = b->value;
    double left = x, right = y;
    unsigned short relation = left == right ? 1 : left > right ? 2 : 4;
    if (mask & relation)
        return 1;
    return 0;
}

static __forceinline const s_realt *Real(const Tuple *t)
{
    return (const s_realt *)t->real;
}

static __forceinline bool IsZero(const Tuple *t)
{
    return t->kind == 7 && t->constant.value == 0;
}

static __forceinline bool IsNumber(const Tuple *t)
{
    return _FMcompare(1, Real(t), Real(t)) != 0;
}

static __forceinline bool IsStackOrStatic(const tagSYM *sym)
{
    return sym->storage == 4 || sym->storage == 3 || sym->storage == 5 || sym->storage == 6;
}


// Whether the symbol lies inside its root and does not begin at the root's end. The root is read again at each use, as
// the original does.
static __forceinline bool IsInside(const tagSYM *sym)
{
    int start = sym->root->offset;
    return start <= sym->offset && start + sym->root->size >= sym->size + sym->offset &&
           sym->offset != sym->root->size;
}

static __forceinline unsigned char ConditionOf(const Tuple *t)
{
    if (t->kind == 0x10)
        return t->intrinCondition;
    return t->condition & 0x1f;
}

// Answers whether the outcome of the comparison `t` is known. If so, two constants that compare the same way under every
// condition code are handed back in place of its operands. The third argument is not read.
// @ 0x10061da0 forced 0,1,2,3,4,5,6,19,14,15,16,20,12,21,22,23,26,8,9,27,28,29,11,30,31,32,17,18,24,25,13,36,40,41,42,56,57,10,37,38,39,52,53,54,55,63,64,65,66,67,85,88,7,33,34,35,43,44,45,46,47,48,49,76,73,75,74,77,78,69,71,51,62,70,58,59,60,61,80,81,82,83,84,50,68,86,87,72,79; speed off; reg x$1 edi; prio _x$1#1 first; prio _start$1#1 1; prio _start$1#2 1; reg t639#1 ecx; reg t640#1 eax; prio t666#1 52; prio t664#1 50; frame align pad; counts entry=10000000 fill L9#1=9954068/45932 L9#4=9796531/160763 L17#2=9819559/19678 L14#1=160441/322 L9#2=92/45840 L9#3=42706/3134 L17#3=9839/9839 L73#1=8607/8608 L76#1=4304/4304 L58#1=96/96 L52#1=192/192 L17#4=4920/4919 L17#5=2460/2459 v@1=2:410,4:410,6:410,8:410,10:410,12:409 L17#1=160763/9839237 L65#1=163222/9836778 L65#2=9817104/19674 L66#1=14755/4919 L66#2=2460/2459 L86#1=33/34 L86#2=17/17 L96#1=170035/9829965 L96#2=3397926/6432039 v@2=2:1608010,4:1608010,6:1608010,8:1608009
unsigned char __fastcall GoptCompareSpecialCase(Tuple *t, __int64 *signedRight, __int64 *, unsigned __int64 *left,
                                                unsigned __int64 *right, unsigned char *isUnsigned)
{
    Tuple *a = t->src;
    Tuple *b = a->next;
    unsigned char known = 0;
    unsigned char noSign;
    __int64 z;
    unsigned __int64 x, y;
    if (((t->type.bits & 0x1f000) != 0x5000 || !(State()->module->flags & 0x80000000) || FPMOperationIsAllowed(FPM_3)) &&
        Tuple::CmpLeafs(a, b) == 0) {
        x = 1;
        z = 1;
        y = 1;
        unsigned base = (t->type.bits >> 12) & 0x1f;
        noSign = base == 5 ? 1 : base == 1;
        known = 1;
    }
    if (!known && a->kind == 8 && b->kind == 8 && IsNumber(a) && IsNumber(b)) {
        // The third outcome of each comparison is a value of its own: it is widened from 32 bits.
        int opposite;
        int code = GoptGetCondCode(t);
        noSign = 0;
        switch (code) {
        case 1:
            x = _FMcompare(1, Real(a), Real(b));
            z = 1;
            y = 1;
            known = 1;
            break;
        case 2:
            x = _FMcompare(1, Real(a), Real(b));
            z = 1;
            y = 1;
            known = 1;
            break;
        case 3:
            z = _FMcompare(4, Real(a), Real(b));
            y = z;
            opposite = z == 0;
            x = opposite;
            known = 1;
            break;
        case 4:
            x = _FMcompare(2, Real(a), Real(b));
            opposite = x == 0;
            z = opposite;
            y = z;
            known = 1;
            break;
        case 5:
            z = _FMcompare(5, Real(a), Real(b));
            y = z;
            opposite = z == 0;
            x = opposite;
            known = 1;
            break;
        case 6:
            x = _FMcompare(3, Real(a), Real(b));
            opposite = x == 0;
            z = opposite;
            y = z;
            known = 1;
            break;
        }
    }
    if (!known && t->src->kind == 3) {
        if (IsZero(b) && (t->type.bits & 0x1f000) == 0x2000) {
            noSign = 0;
            GoptGetCondCode(t);
            x = 1;
            z = 0;
            y = 0;
            known = 1;
        } else if (Read_kind(Read_next(t->src)) == 3) {
            tagSYM *first = t->src->sym;
            tagSYM *second = Read_next(t->src)->sym;
            if (first->root == second->root) {
                noSign = 0;
                GoptGetCondCode(t);
                x = first->offset;
                z = second->offset;
                y = second->offset;
                known = 1;
            } else if ((IsStackOrStatic(first) || IsStackOrStatic(second)) && IsInside(first) &&
                       IsInside(second)) {
                unsigned char code = GoptGetCondCode(t);
                if (code == 1 || code == 2) {
                    noSign = 0;
                    x = 0;
                    z = 1;
                    y = 1;
                    known = 1;
                }
            }
        }
    }
    if (!known && (t->type.bits & 0x1f000) == 0x2000) {
        noSign = 0;
        Tuple *operand;
        Tuple *use = Tuple::FindUseSym(t, t->dst->sym, &operand);
        int code = ConditionOf(use);
        switch (code) {
        case 3:
            if (IsZero(b)) {
                x = 1;
                z = 0;
                y = 0;
                known = 1;
            }
            break;
        case 4:
            if (IsZero(a)) {
                x = 0;
                z = 1;
                y = 1;
                known = 1;
            }
            break;
        case 5:
            if (IsZero(a)) {
                x = 0;
                z = 1;
                y = 1;
                known = 1;
            }
            break;
        case 6:
            if (IsZero(b)) {
                x = 1;
                z = 0;
                y = 0;
                known = 1;
            }
            break;
        }
    }
    if (known) {
        *left = x;
        *right = y;
        *signedRight = z;
        *isUnsigned = noSign;
    }
    return known;
}

// build: ltcg
// Functions of lur.obj that rename the instructions of an induction variable.
#include "lur.h"

// NoCodeGenPass is an AccessControlled<int, ValidateNoWorkerWrite> in the original: the wrapper is what gives the
// global its public name.
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

// A symbol, as far as these functions read it.
struct tagSYM {
    char field_0[8];                // 0
    unsigned char kind;             // 8
    unsigned char field_9;          // 9
    unsigned char field_a;          // a
    char field_b;                   // b
    tagSYM *field_c;                // c
    int field_10;                   // 10
    int field_14;                   // 14
    int field_18;                   // 18
    int field_1c;                   // 1c
    int field_20;                   // 20
    int field_24;                   // 24
    int field_28;                   // 28
    char field_2c[0x18];            // 2c
    int field_44;                   // 44
};

enum FPMOperation { FPM_OP_11 = 0xb };

__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
int __fastcall LurSymsEqual(tagSYM *a, tagSYM *b);
Tuple *__fastcall LurInsertIntermediateIv(Tuple *a, Tuple *b, Tuple *c, __int64 d);
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation op);
int __fastcall LurStillInLoop(tagLOOP *loop, Tuple *t);
int __fastcall SsaCountRealUses(int n);
int __fastcall LurReductionOnlyInStride(tagLOOP *loop, Tuple *t, tagSYM *sym);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// The kind of a tuple or a symbol, read again at each use as the original does.
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline unsigned char SymKind(tagSYM *sym) { return *(volatile unsigned char *)&sym->kind; }
static __forceinline tagSYM *SymOf(Tuple *t) { tagSYM *sym = t->sym; __assume(t != 0); return sym; }
static __forceinline Tuple *PrevOf(Tuple *t) { return *(Tuple *volatile *)&t->prev; }
static __forceinline unsigned long OpOf(Tuple *t) { unsigned long op = t->opcode; __assume(t != 0); return op; }

static __forceinline unsigned char Flags9(tagSYM *sym) { unsigned char f = sym->field_9; __assume(sym != 0); return f; }
// Kinds 1 and 2 have a symbol.
static __forceinline int HasSym(unsigned char kind) { int mask = (1 << kind) & 6; if (!mask) return 0; return mask; }

static __forceinline int HasSym2(unsigned char kind) { signed char shift = kind; int mask = (1 << shift) & 6; if (!mask) return 0; return mask; }
// Whether a tuple may be renamed: a constant IV or an increment of one.
static __forceinline int Admissible(Tuple *t, unsigned char kind, int noCodeGen)
{
    if (noCodeGen)
        return kind == 1 || (kind == 2 && (SymOf(t)->field_44 & 4));
    if (kind == 1)
        return 1;
    if (kind != 2)
        return 0;
    if (SymOf(t)->field_c->field_10 != 0)
        return 0;
    tagSYM *sym = SymOf(t);
    if (SymKind(sym) == 4 || SymKind(sym) == 3 || SymKind(sym) == 5 || SymKind(sym) == 6)
        return !(Flags9(sym) & 2) || !(sym->field_a & 0x80);
    return 0;
}

// Whether a tuple may be renamed: a constant IV or an increment of one.
static __forceinline int AdmissibleSource(Tuple *t, unsigned char kind, int noCodeGen)
{
    if (noCodeGen)
        return kind == 1 || (kind == 2 && (SymOf(t)->field_44 & 4));
    if (kind == 1)
        return 1;
    if (kind != 2)
        return 0;
    if (SymOf(t)->field_c->field_10 != 0)
        return 0;
    tagSYM *sym = *(tagSYM *volatile *)&t->sym;
    if (SymKind(sym) == 3 || SymKind(sym) == 4 || SymKind(sym) == 5 || SymKind(sym) == 6)
        return !(Flags9(sym) & 2) || !(sym->field_a & 0x80);
    return 0;
}

// The body is here so that the link knows that the call leaves edx alone.
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    for (; t; t = t->prev)
        if (t->kind == 0x19)
            return *(tagBLOCK **)&t->field_28;
    return 0;
}

// @ 0x10089790 open 92% regalloc: with registers forced (noCodeGen esi, q edi, p edx, kind bl, seen ebx, count eax) and slots, two things stay besides the block order: the original does not turn the first loop round (it jumps back to the test at its top), and it loads last again after the second test of q's prev instead of before the test of q
Tuple *__fastcall LurDeriveReduction(Tuple *t, tagLOOP *loop, Tuple **a, Tuple **b)
{
    Tuple *last = 0;
    if ((t->dst->type.bits & 0x1f000) == 0x5000 && !FPMOperationIsAllowed(FPM_OP_11))
        return 0;
    int n = 0;
    *a = 0;
    int found = 0;
    Tuple *src = t->src;
    for (Tuple *p = src; p; p = p->next) {
        if (++n > 2)
            return 0;
    }
    for (Tuple *p = src; p; p = p->next) {
        Tuple *q = p->prev;
        if (q && PrevOf(q) && LurStillInLoop(loop, PrevOf(q)))
            last = PrevOf(q);
        else if (_ReadWriteBarrier(), q && PrevOf(q)) {
            *b = PrevOf(q);
            found = 1;
        }
    }
    if (!found || !last)
        return 0;
    if (OpOf(last) != 0x510 && OpOf(last) != 0x517)
        return 0;
    int noCodeGen = NoCodeGenPass;
    Tuple *s = last->src;
    if (!AdmissibleSource(s, KindOf(s), noCodeGen))
        return 0;
    if (!PrevOf(s) || *(volatile unsigned char *)&s->kind == 4)
        return 0;
    Tuple *q = PrevOf(s)->prev;
    *a = q;
    if (!q)
        return 0;
    if (OpOf(q) != 0x52c && OpOf(q) != 0x52d)
        return 0;
    Tuple *d = q->dst;
    if (!HasSym(d->kind) || !SymOf(d)->field_18) {
        if (SsaCountRealUses((unsigned)d->field_14 >> 2) != 1)
            return 0;
    }
    int seen = 0;
    volatile int count = seen;          // the original writes it to the stack and reads it back
    int flag = 0, idx = 0, found2 = 0;
    Tuple *p = q->src;
    if (p) {
        Tuple *dst = t->dst;
        do {
            Tuple *prev = PrevOf(p);
            if (prev == dst) {
                if (OpOf(q) == 0x52d && idx > 0)
                    return 0;
                if (seen) {
                    found2 = count;
                } else {
                    count = 1;
                    found2 = 1;
                }
            } else {
                unsigned char kind = p->kind;
                if ((HasSym(kind) && SymOf(p)->field_18) ||
                    (Admissible(p, kind, noCodeGen) && p->prev &&
                     loop == *(tagLOOP **)((char *)Tuple::FindBlock(p->prev->prev) + 0xac)))
                    flag = 1;
                if (kind != 2 && !(HasSym2(kind) && SymOf(p)->kind == 3))
                    return 0;
                found2 = count;
            }
            p = p->next;
            ++idx;
            if (!p)
                break;
            seen = count;
        } while (1);
    }
    if (found2 && flag && LurReductionOnlyInStride(loop, q, last->dst->sym))
        return last;
    return 0;
}

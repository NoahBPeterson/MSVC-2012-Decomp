// Vectoriser: whether a structure access is invariant in the loop.
#include "vect.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(prev)
CHECKED_READ(next)
CHECKED_READ(def)

struct LoopScope {
    char pad_0[0x20];
    Tuple *iv;                      // 0x20
    Tuple *firstMarker;             // 0x24
};

struct tagSYM {
    char pad_0[8];
    unsigned char storage;          // 0x08
    char pad_9[0xf];
    Tuple *def;                     // 0x18
    char pad_1c[4];
    int reg;                        // 0x20
};

bool __fastcall VECT_ScalarIsInvariantUserVar(Tuple *t, Tuple *loop);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
extern const unsigned long RegAttrib[];

static __forceinline tagSYM *SymOf(Tuple *t) { return *(tagSYM **)((char *)t + 0x24); }
static __forceinline tagSYM *RegOf(Tuple *t) { return *(tagSYM **)((char *)t + 0x28); }
static __forceinline int InMask(int bit, int mask)
{
    int hit = (1 << bit) & mask;
    if (!hit)
        return 0;
    return hit;
}
static __forceinline int IsSym(Tuple *t) { return InMask(Read_kind(t), 6); }
static __forceinline bool IsInt(Tuple *t) { return Read_kind(t) == 7; }
static __forceinline bool IsAddressConst(Tuple *t) { return (t->condition & 0x1f) == 0x1e; }
// Read again at every use in the original.
static __forceinline Tuple *NextOf(Tuple *t)
{ return *(Tuple *volatile *)&t->next; }
static __forceinline Tuple *PrevOf(Tuple *t)
{ return *(Tuple *volatile *)&t->prev; }
static __forceinline LoopScope *ScopeOf(Tuple *t) { return (LoopScope *)t->field_3c; }

// A use without a definition of its own that the loop's induction variable defines.
static __forceinline bool IsLoopIv(Tuple *t)
{
    if (!IsSym(t))
        return false;
    if (IsSym(t) && SymOf(t)->def)
        return false;
    Tuple *use = t->prev;
    if (!use || !use->prev)
        return false;
    return Read_kind(PrevOf(use)) == 0x1f && use == ScopeOf(PrevOf(use))->iv;
}

// A leaf that is no candidate: its own definition is followed instead.
static __forceinline bool IsCandidate(Tuple *t, Tuple *loop)
{
    if (Read_kind(t) == 2 && IsLoopIv(t))
        return false;
    if (IsSym(t) && SymOf(t)->storage == 3)
        return false;
    if (!IsSym(t) && !InMask(Read_kind(t), 0x60))
        return false;
    if (Read_kind(t) == 1 && RegOf(t) && RegOf(t)->storage == 1 && (RegAttrib[RegOf(t)->reg] & 4))
        return false;
    if (!t->prev || !(t->prev->field_14 & ~3) || !t->prev->prev)
        return false;
    return VECT_ScalarIsInvariantUserVar(t, loop);
}

// @ 0x101606e0 open 91% regalloc: with reg _leaf$1#1 ebx, left are the constant 6 kept in edx (ours: immediates), the second read of the kind (the original keeps it in bl), the late push of ebx and the block order
bool __fastcall VECT_IsInvariantStructAccess(Tuple *access, Tuple *loop)
{
    if (!loop || access->opcode != 0x512)
        return false;
    unsigned base = access->type.BaseType();
    if (!InMask(base, 0x1e) && base != 5)
        return false;

    Tuple *leaf = access->src;
    Tuple *ref = leaf->src;
    if (!IsSym(ref) || !SymOf(ref)->def)
        return false;

    Tuple *def = Read_def(SymOf(ref));
    while (def && def->opcode == 0x52c) {
        Tuple *addr = def->src;
        if (IsInt(addr) && IsAddressConst(addr))
            addr = addr->next;
        else if (Read_kind(NextOf(addr)) != 7 || !IsAddressConst(NextOf(addr)))
            return false;

        unsigned char kind = Read_kind(addr);
        if (IsCandidate(addr, loop)) {
            for (Tuple *t = ScopeOf(loop)->firstMarker; t; t = t->next)
                if (t->flags & 1)
                    for (Tuple *dst = t->dst; dst; dst = dst->next)
                        if (ItfPartialInterf(dst, leaf))
                            return false;
            return true;
        }
        if (!((1 << kind) & 6))
            return false;
        def = SymOf(addr)->def;
    }
    return false;
}

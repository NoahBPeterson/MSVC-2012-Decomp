// Vectoriser: whether a structure access is invariant in the loop.
#include "vect.h"
#include "accessors.h"

CHECKED_READ(kind)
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

static __forceinline int InMask(int kind, int mask)
{
    int hit = (1 << kind) & mask;
    if (!hit)
        return 0;
    return hit;
}
static __forceinline int IsSym(Tuple *t) { return InMask(Read_kind(t), 6); }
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
    if (IsSym(t) && t->sym->def)
        return false;
    Tuple *use = t->prev;
    if (!use || !use->prev)
        return false;
    unsigned char user = Read_kind(PrevOf(use));
    __assume(user < 64);            // loads the kind before the compare, as the original does
    return user == 0x1f && use == ScopeOf(PrevOf(use))->iv;
}

// A leaf that is no candidate: its own definition is followed instead.
static __forceinline bool IsCandidate(Tuple *t, Tuple *loop)
{
    // The original keeps one copy of the kind for all of these tests and still makes every test. With one variable
    // the compiler would merge the tests, so each of them has its own.
    const unsigned char symKind = Read_kind(t);
    const unsigned char operandKind = Read_kind(t);
    const unsigned char memoryKind = Read_kind(t);
    const unsigned char registerKind = Read_kind(t);
    // Only an operand of kind 2 can pass the invariant-variable test.
    if (Read_kind(t) != 2 || IsLoopIv(t))
        return false;
    if (InMask(symKind, 6) && t->sym->storage == 3)
        return false;
    if (!InMask(operandKind, 6) && !InMask(memoryKind, 0x60))
        return false;
    if (registerKind == 1 && t->reg && t->reg->storage == 1 && (RegAttrib[t->reg->reg] & 4))
        return false;
    if (!t->prev || !(t->prev->field_14 & ~3) || !t->prev->prev)
        return false;
    if (!VECT_ScalarIsInvariantUserVar(t, loop))
        return false;
    return true;
}

// Whether anything the loop stores may overlap the leaf.
static __forceinline bool LoopStoresTo(Tuple *loop, Tuple *leaf)
{
    for (Tuple *t = ScopeOf(loop)->firstMarker; t; t = t->next)
        if (t->flags & 1)
            for (Tuple *dst = t->dst; dst; dst = dst->next)
                if (ItfPartialInterf(dst, leaf))
                    return true;
    return false;
}

// @ 0x101606e0 forced 0,2,3,5,6,7,36,8,9,12,37,47,48,1,49,13,14,15,16,17,18,19,20,22,23,24,26,30,31,32,33,38,39,40,41,44,45,46,42,43,21,34,35,4~/10,11,25,27,28,29; reg _leaf$1 ebx
bool __fastcall VECT_IsInvariantStructAccess(Tuple *access, Tuple *loop)
{
    // One test each: the original keeps this way out apart from the one below, and saves ebx after it.
    if (!loop)
        return false;
    if (access->opcode != 0x512)
        return false;
    unsigned base = access->type.BaseType();
    if (!InMask(base, 0x1e) && base != 5)
        return false;

    Tuple *leaf = access->src;
    Tuple *ref = leaf->src;
    if (IsSym(ref) && ref->sym->def) {
        Tuple *def = Read_def(ref->sym);
        while (def && def->opcode == 0x52c) {
            Tuple *addr = def->src;
            if (addr->kind == 7 && IsAddressConst(addr))
                addr = addr->next;
            else if (Read_kind(NextOf(addr)) != 7 || !IsAddressConst(NextOf(addr)))
                break;

            unsigned char kind = Read_kind(addr);
            if (IsCandidate(addr, loop)) {
                if (LoopStoresTo(loop, leaf))
                    break;
                return true;
            }
            if (!((1 << kind) & 6))
                break;
            def = addr->sym->def;
        }
    }
    return false;
}

// build: ltcg /Ob1 /EHs-c-
#include "tuple.h"
#include "pool.h"
#include <map>
struct tagSYM {
    char field_0[0x14];
    int lifetime;
};
struct RefList {
    RefList *next;
    Tuple *instruction;
};
struct RefLifetimeInfo {
    Tuple *operand;
    bool field_4, merged;
    RefList *definitions, *uses;
};
typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);
class RefCounting {
    LifetimeMap lifetimes;
    void FixupInlineReturn(Tuple *, Tuple *);
    __forceinline RefLifetimeInfo *lookup(int key) { return lifetimes[key]; }
};
static __forceinline int LifetimeOf(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0xe;
    __assume(mask <= 0xe);
    int r = mask ? t->sym->lifetime : 0;
    __assume(r != -1);
    return r;
}

// The linked setter preserves the destination in ecx.
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (field_14 & 3) | (value << 2);
}

// @ 0x1008d3b0 open 97% regalloc: with c2force's `prio _p$1 last` everything agrees but the block order and one unused stack slot: p gets a slot of its own although it is never stored (frame 0x14, not 0x10), and c2force refuses to join it with another one (all are live together). Not found: a spelling without that slot (a cursor of its own behind the null test, helpers for either loop, one cursor for both, barriers), nor another allocation order (each of p, list, old, target and the key at every place)
void RefCounting::FixupInlineReturn(Tuple *instr, Tuple *operand)
{
    int key = LifetimeOf(operand);
    int oldKey = LifetimeOf(instr->dst);
    RefLifetimeInfo *old = lifetimes[oldKey];
    RefLifetimeInfo *target = lookup(key);
    RefList *list = old->definitions;
    for (RefList *p = old->definitions; p; p = p->next) {
        Tuple *dst = Tuple::AppendDst(p->instruction, operand);
        dst->set_ssa_DefNo(0);
        dst->field_14 &= ~3;
        dst->ud_link = 0;
    }
    while (list->next)
        list = list->next;
    list->next = target->definitions;
    target->definitions = list;
    old->merged = true;
    instr->dst->sym->lifetime = key;
}

// A second caller with another value, so that the link keeps the argument of the call above.
void SetDefNo(Tuple *t, unsigned n) { t->set_ssa_DefNo(n); }

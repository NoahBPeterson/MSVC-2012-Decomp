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

// @ 0x1008d3b0 open 95% regalloc: what is left is the block order and the copy of list into p. With c2force's copyprop L7#2 off the test runs on eax and old, oldKey and key get the original's slots, but p then keeps an unused slot of its own (frame 0x14, not 0x10); a dozen spellings of the two loops (while, do, helpers, one cursor for both, barriers) give no better
void RefCounting::FixupInlineReturn(Tuple *instr, Tuple *operand)
{
    int key = LifetimeOf(operand);
    int oldKey = LifetimeOf(instr->dst);
    RefLifetimeInfo *old = lifetimes[oldKey];
    RefLifetimeInfo *target = lookup(key);
    RefList *list = old->definitions;
    for (RefList *p = list; p; p = p->next) {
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

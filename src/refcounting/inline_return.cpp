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
    return mask ? t->sym->lifetime : 0;
}

// The linked setter preserves the destination in ecx.
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    field_14 = (field_14 & 3) | (value << 2);
}

// @ 0x1008d3b0 open 90% frame: oldKey reuses the operand slot instead of old; the list cursor test and the zero argument to set_ssa_DefNo also differ.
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
    RefList *tail = list;
    while (tail->next)
        tail = tail->next;
    tail->next = target->definitions;
    target->definitions = list;
    old->merged = true;
    instr->dst->sym->lifetime = key;
}

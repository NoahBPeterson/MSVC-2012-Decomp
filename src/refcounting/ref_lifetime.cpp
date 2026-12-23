// build: /Ob1 /EHs-c-
#include "tuple.h"
#include "pool.h"
#include <map>
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[11];
    int lifetime;
    char field_18[0x19];
    unsigned char flags;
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
class RefLifetimeInfoArray {
public:
    LifetimeMap entries;
    RefLifetimeInfo *AddRefLifetime(int);
};
class RefCounting {
    RefLifetimeInfoArray lifetimes;
    bool field_8;
    int lifetimeCount;
    bool CanCreateLifetime(Tuple *);
    void CreateRefLifetime(Tuple *, Tuple *);
};
char *getmem(unsigned, unsigned);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline unsigned SymMask(Tuple *p)
{
    unsigned mask = (1u << p->kind) & 0xe;
    __assume(mask <= 0xe);
    return mask;
}
static __forceinline void Prepend(RefList *&list, Tuple *instr)
{
    RefList *node = (RefList *)getmem(8, sizeof(RefList));
    node->instruction = instr;
    node->next = list;
    list = node;
}

// @ 0x1004e9e0 forced 0,1,2,3,7,8,9,11,14,15,16,12,13,4,5,6,10
void RefCounting::CreateRefLifetime(Tuple *instr, Tuple *operand)
{
    if (!CanCreateLifetime(operand))
        return;
    RefLifetimeInfo *info;
    if (SymMask(operand) && operand->sym->kind != 2 && operand->sym->lifetime) {
        tagSYM *sym = operand->sym;
        int key = 0;
        signed char kind = (signed char)operand->kind;
        _ReadWriteBarrier(); // Reload the lifetime, but reuse the kind from the first test.
        unsigned mask = (1u << kind) & 0xe;
        __assume(mask <= 0xe);
        if (mask)
            key = sym->lifetime;
        int lookup = key;
        info = lifetimes.entries[lookup];
    } else {
        int key = ++lifetimeCount;
        info = lifetimes.AddRefLifetime(key);
        operand->sym->lifetime = key;
        info->operand = operand;
    }
    if (SymMask(operand) && (operand->sym->flags & 2))
        info->field_4 = true;
    if (instr->opcode == 0x521 || instr->opcode == 0x522)
        Prepend(info->uses, instr);
    else
        Prepend(info->definitions, instr);
}

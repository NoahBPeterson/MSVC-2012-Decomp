// build: /Ob1 /EHs-c-
#include "tuple.h"
#include "pool.h"
#include <map>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[11];
    int lifetime;
};
struct RefLifetimeInfo {
    char field_0[16];
    bool field_10;
};
typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);
class RefCounting {
    LifetimeMap lifetimes;
    void PropagateRefLifetimeLeaf(Tuple *, Tuple *, Tuple *);
    void PropagateRefLifetimeInstr(tagFUNC *, Tuple *);
};
static __forceinline bool HasLifetime(Tuple *p)
{
    return ((1u << p->kind) & 0xe) && p->sym->kind != 2 && p->sym->lifetime;
}

// @ 0x1008c3b0 forced 0,1,2,3,23,18,19,20,21,22,11,12,13,14,15,17,4,9,10,5,6,7,8,16; conv ?PropagateRefLifetimeLeaf@RefCounting@@AAEXPAVTuple@@00@Z dead=3; reg sym edx
void RefCounting::PropagateRefLifetimeInstr(tagFUNC *, Tuple *instr)
{
    switch (instr->opcode) {
    case 0x50d: case 0x510:
        if (((unsigned short)instr->type.bits & 0xfff) == 8 && HasLifetime(instr->src))
            PropagateRefLifetimeLeaf(instr->dst, instr->src, instr);
        break;
    case 0x528: {
        Tuple *p = instr->src;
        unsigned mask = (1u << p->kind) & 0xe;
        __assume(mask <= 0xe);
        tagSYM *sym;
        if (mask && (sym = p->sym)->kind != 2 && sym->lifetime) {
            signed char kind = (signed char)p->kind;
            _ReadWriteBarrier(); // The second kind test guards a fresh lifetime load.
            unsigned test = (1u << kind) & 0xe;
            __assume(test <= 0xe);
            int key = test ? sym->lifetime : 0;
            lifetimes[key]->field_10 = true;
        }
        break;
    }
    case 0x529:
        for (Tuple *p = instr->src; p; p = p->next) {
            if (HasLifetime(p)) {
                PropagateRefLifetimeLeaf(instr->dst, p, instr);
                break;
            }
        }
    }
}

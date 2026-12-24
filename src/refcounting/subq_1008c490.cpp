// build: /Ob1 /EHs-c-
#include "pool.h"
#include <map>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM {
    char field_0[8];
    unsigned char kind;   // 0x08
    char field_9[11];
    int lifetime;         // 0x14
    char field_18[0x19];
    unsigned char flags; // 0x31
};

class Tuple {
public:
    char field_0[12];
    unsigned char kind;
    char field_d[0x17];
    tagSYM *sym;

    static int __fastcall CmpLeafs(Tuple *, Tuple *);
    static void __fastcall SetManagedInfoFromTuple(Tuple *, Tuple *);
};

struct RefLifetimeInfo {
    Tuple *operand;
    char field_4[0x14];
    bool notMerged;
};

typedef UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > LifetimeAllocator;
typedef std::map<int, RefLifetimeInfo *, std::less<int>, LifetimeAllocator> LifetimeMap;
template<> RefLifetimeInfo *&LifetimeMap::operator[](const int &);

class RefCounting {
    LifetimeMap lifetimes;
    void PropagateRefLifetimeLeaf(Tuple *, Tuple *, Tuple *);
};

static __forceinline unsigned KindMask(int kind)
{
    unsigned mask = (1u << kind) & 0xe;
    __assume(mask <= 0xe);
    return mask;
}

// @ 0x1008c490 forced 0,1,2,3,4,6,7,9,19,20,5,8/10,11,12,13,14,15,16,17,18
void RefCounting::PropagateRefLifetimeLeaf(Tuple *a, Tuple *b, Tuple *)
{
    tagSYM *sym;
    unsigned char operandKind = a->kind;
    if (KindMask(operandKind) && (sym = a->sym)->kind != 2 && sym->lifetime) {
        // The comparison and the map lookup test the same kind separately.
        // Keep the signed shift count and the checked lookup read distinct.
        signed char kind = (signed char)operandKind;
        __assume(a != 0);
        unsigned char lookupKind = a->kind;
        __assume(lookupKind < 32);
        unsigned destMask = KindMask(kind);
        _ReadWriteBarrier(); // Reuse the kind and symbol, but reload the lifetime.
        int dest = destMask ? sym->lifetime : 0;
        int src = KindMask(b->kind) ? b->sym->lifetime : 0;
        if (dest != src) {
            // Both lookups use map::operator[](const int&), even for the zero key.
            int key = KindMask(lookupKind) ? sym->lifetime : 0;
            RefLifetimeInfo *info = lifetimes[key];
            if (!Tuple::CmpLeafs(a, info->operand)) {
                key = KindMask(a->kind) ? a->sym->lifetime : 0;
                lifetimes[key]->notMerged = true;
            } else {
                a->sym->flags |= 2;
            }
            return;
        }
    }
    Tuple::SetManagedInfoFromTuple(a, b);
}

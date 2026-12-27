// The start of the global optimiser's expression hash (hash.obj).
#include "context.h"
typedef unsigned __int64 BitWord;

enum tagMEMPOOL { MEMPOOL_HASH = 13 };

// Sparse vectors, as in src/bitvect/storage.h.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;             // 0x00  first bit of the 64 the node stands for
    BitWord bits;                       // 0x04
    tagSBV *next;                       // 0x0c
};

struct tagSBVNEXTPOS {
    tagSBV *node;                       // 0x00
    BitWord remaining;                  // 0x04
};
#pragma pack(pop)

struct tagBV {
    union {
        tagSBV *head;                   // 0x00
        tagBV *nextFree;                // 0x00  on the free list
    };
    signed char pool;                   // 0x04
};

// The free nodes and vectors of each pool.
struct VectorPools {
    tagSBV *firstFree[47];
    tagSBV *lastFree[47];
    tagBV *freeVectors[47];
};

// The indirect map the hash keeps for indirect operands.
class IndirMap {
public:
    void *head;
    int field_4;
};

struct tagPAS;

// The symbol that others are parts of.
struct SymInfo {
    char pad_0[4];
    SymInfo *whole;                     // 0x04
    char pad_8[4];
    SymInfo *type;                      // 0x0c
    char pad_10[0x10];
    unsigned flags;                     // 0x20
};

struct HashSym {
    char pad_0[8];
    unsigned char kind;                 // 0x08
    char pad_9[3];
    SymInfo *info;                      // 0x0c
    HashSym *next;                      // 0x10  the next with the same value
    char pad_14[0xc];
    unsigned number;                    // 0x20  its bit in the sets
    char pad_24[0x14];
    tagPAS *members;                   // 0x38  of a symbol of kind 12
};

struct tagPAS {
    tagPAS *next;                      // 0x00
    HashSym *sym;                       // 0x04
};

struct SymListRef {
    unsigned index;                     // 0x00  whose list it has
    void *field_4;
    void *field_8;
    void *field_c;
};

extern const BitWord BIT_masks[];

void __fastcall freemem(tagMEMPOOL pool);
char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *dst, int value, unsigned size);
#pragma function(memset)
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
unsigned long __fastcall SbvCount(tagBV *bv);
template <int Pool, class T> T *__fastcall Allocate();

// BvAllocPbv, inlined.
static __forceinline tagBV *AllocateVector(int pool)
{
    tagBV *bv = (*(VectorPools *)tlsContext.firstFreeNode).freeVectors[pool];
    if (bv) {
        (*(VectorPools *)tlsContext.firstFreeNode).freeVectors[pool] = bv->nextFree;
        bv->head = 0;
    } else {
        bv = (tagBV *)getmem(pool, sizeof(tagBV));
    }
    bv->pool = pool;
    return bv;
}

// SbvAlloc, inlined: a refill takes ten nodes and returns the first.
static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = (*(VectorPools *)tlsContext.firstFreeNode).firstFree[pool];
    if (node) {
        (*(VectorPools *)tlsContext.firstFreeNode).firstFree[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
        (*(VectorPools *)tlsContext.firstFreeNode).firstFree[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        (*(VectorPools *)tlsContext.firstFreeNode).lastFree[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// SbvGetOrAddNode, inlined.
static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned bit)
{
    unsigned first = bit & ~63u;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = AllocateNode(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetBit(tagBV *bv, unsigned bit)
{
    GetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 63];
}

static __forceinline bool IsPart(HashSym *sym)
{
    SymInfo *info = sym->info;
    return info->type->whole && info->whole && (info->whole->flags & 0x400);
}

static __forceinline tagBV *NewVector()
{
    tagBV *bv = BvAllocPbv(MEMPOOL_HASH);
    bv->pool = MEMPOOL_HASH;
    return bv;
}

// The assertion keeps the two reads of the count apart, as in the original.
static __forceinline unsigned ListCount(CContext *state)
{
    __assume(state != 0);
    return state->tls_ec48;
}

// @ 0x101268a0 forced 0,1,2,3,4,5,6,7,8,9,10,11,22,23,24,25,26,27,30,31,32,33,12,13,14,15,16,48,49,50,17,18,19,20,21,34,35,36,37,38,39,40,46,56,28,29,51,52,53,54,55,60,47,41,42,43,44,61,45/57,58,59; lines docs/forced/101268a0.txt
#pragma optimize("t", on)
void __fastcall HshInit()
{
    freemem(MEMPOOL_HASH);
    memset(tlsContext.tls_e0f0, 0, sizeof(tlsContext.tls_e0f0));
    tlsContext.tls_e284 = 0;
    tlsContext.tls_eac4 = Allocate<13, IndirMap>();
    tlsContext.tls_e288 = 0;
    tlsContext.tls_e28c = -1;
    unsigned size = tlsContext.tls_ebc4 * sizeof(tagBV *) + sizeof(tagBV *);
    tlsContext.aliasSets = (tagBV **)getmem(MEMPOOL_HASH, size);
    tlsContext.tls_e294 = (tagBV **)getmem(MEMPOOL_HASH, size);
    tlsContext.tls_e29c = (tagBV **)getmem(MEMPOOL_HASH, size);
    tlsContext.tls_e2a0 = (tagBV **)getmem(MEMPOOL_HASH, size);

    tagSBVNEXTPOS pos;
    unsigned index;
    for (index = SbvNextEx(tlsContext.tls_ebfc, &pos); index != ~0u; index = SbvNextEx(0, &pos)) {
        tlsContext.tls_e294[index] = NewVector();
        tlsContext.aliasSets[index] = NewVector();
    }

    for (index = SbvNextEx(tlsContext.activeSymSets, &pos); index != ~0u; index = SbvNextEx(0, &pos)) {
        tlsContext.aliasSets[index] = AllocateVector(MEMPOOL_HASH);
        tlsContext.tls_e29c[index] = AllocateVector(MEMPOOL_HASH);
        tlsContext.tls_e2a0[index] = AllocateVector(MEMPOOL_HASH);

        unsigned list = index;
        if (list >= ListCount(&tlsContext))
            list = ((SymListRef *&)tlsContext.pasMap)[list - ListCount(&tlsContext)].index;
        tagPAS *node = tlsContext.pasLists[list];
        tagPAS *outer = 0;                 // the node whose members are being read
        while (node) {
            HashSym *sym = node->sym;
            if (sym->kind == 12) {
                outer = node;
                node = sym->members;
                if (!node) {
                    node = outer->next;
                    continue;
                }
                sym = node->sym;
            }
            if (!IsPart(sym)) {
                SetBit(tlsContext.tls_e29c[index], sym->number);
                do {
                    SetBit(tlsContext.tls_e2a0[index], sym->number);
                    sym = sym->next;
                } while (sym);
            }
            node = node->next;
            if (!node && outer) {
                node = outer->next;
                outer = 0;
            }
        }
    }

    if (SbvCount(tlsContext.symSets) < 350)
        tlsContext.tls_e2a4 = NewVector();
    else
        tlsContext.tls_e2a4 = 0;
    tlsContext.tls_e2a8 = NewVector();
    tlsContext.killedByCalls = NewVector();
    tlsContext.tls_e2b0 = NewVector();
    tlsContext.tls_eabc = NewVector();
    tlsContext.tls_eac0 = NewVector();
}
#pragma optimize("", on)

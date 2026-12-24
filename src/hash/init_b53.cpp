// The start of the global optimiser's expression hash (hash.obj).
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

struct SymNode;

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
    SymNode *members;                   // 0x38  of a symbol of kind 12
};

struct SymNode {
    SymNode *next;                      // 0x00
    HashSym *sym;                       // 0x04
};

struct SymListRef {
    unsigned index;                     // 0x00  whose list it has
    void *field_4;
    void *field_8;
    void *field_c;
};

// The compiler's thread block.
struct ThreadState {
    char pad_0[0x450];
    VectorPools pools;                  // 0x450
    char pad_684[0xe0f0 - 0x684];
    void *buckets[0x65];                // 0xe0f0
    unsigned count;                     // 0xe284
    int field_e288;                     // 0xe288
    int field_e28c;                     // 0xe28c
    void *field_e290;                   // 0xe290
    tagBV **sets_e294;                  // 0xe294
    tagBV **sets_e298;                  // 0xe298
    tagBV **sets_e29c;                  // 0xe29c
    tagBV **sets_e2a0;                  // 0xe2a0
    tagBV *set_e2a4;                    // 0xe2a4
    tagBV *set_e2a8;                    // 0xe2a8
    tagBV *set_e2ac;                    // 0xe2ac
    tagBV *set_e2b0;                    // 0xe2b0
    char pad_e2b4[0xeabc - 0xe2b4];
    tagBV *set_eabc;                    // 0xeabc
    tagBV *set_eac0;                    // 0xeac0
    IndirMap *indirMap;                 // 0xeac4
    char pad_eac8[0xebc4 - 0xeac8];
    unsigned lastIndex;                 // 0xebc4
    char pad_ebc8[0xebf0 - 0xebc8];
    SymNode **lists;                    // 0xebf0  of the first `listCount` indices
    void *field_ebf4;                   // 0xebf4
    tagBV *set_ebf8;                    // 0xebf8
    tagBV *set_ebfc;                    // 0xebfc
    tagBV *set_ec00;                    // 0xec00
    char pad_ec04[0xec1c - 0xec04];
    SymListRef *moreLists;              // 0xec1c  of the indices after them
    char pad_ec20[0xec48 - 0xec20];
    unsigned listCount;                 // 0xec48
};
extern __declspec(thread) ThreadState tls_0;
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
    tagBV *bv = tls_0.pools.freeVectors[pool];
    if (bv) {
        tls_0.pools.freeVectors[pool] = bv->nextFree;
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
    tagSBV *node = tls_0.pools.firstFree[pool];
    if (node) {
        tls_0.pools.firstFree[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_0.pools.firstFree[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_0.pools.lastFree[pool] = end;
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
static __forceinline unsigned ListCount(ThreadState *state)
{
    __assume(state != 0);
    return state->listCount;
}

// @ 0x101268a0 open 92% regalloc: calls, branches and memory accesses agree; with the lines of docs/forced/101268a0.txt (padded frame, a guessed profile) about 25 instructions still differ besides the block order, in registers and spills, and the frame is 8 bytes smaller: the original keeps the thread block in memory in the walk over the symbols and loads it for each use, here ebx holds it
#pragma optimize("t", on)
void __fastcall HshInit()
{
    freemem(MEMPOOL_HASH);
    memset(tls_0.buckets, 0, sizeof(tls_0.buckets));
    tls_0.count = 0;
    tls_0.indirMap = Allocate<13, IndirMap>();
    tls_0.field_e288 = 0;
    tls_0.field_e28c = -1;
    unsigned size = tls_0.lastIndex * sizeof(tagBV *) + sizeof(tagBV *);
    tls_0.sets_e298 = (tagBV **)getmem(MEMPOOL_HASH, size);
    tls_0.sets_e294 = (tagBV **)getmem(MEMPOOL_HASH, size);
    tls_0.sets_e29c = (tagBV **)getmem(MEMPOOL_HASH, size);
    tls_0.sets_e2a0 = (tagBV **)getmem(MEMPOOL_HASH, size);

    tagSBVNEXTPOS pos;
    unsigned index;
    for (index = SbvNextEx(tls_0.set_ebfc, &pos); index != ~0u; index = SbvNextEx(0, &pos)) {
        tls_0.sets_e294[index] = NewVector();
        tls_0.sets_e298[index] = NewVector();
    }

    for (index = SbvNextEx(tls_0.set_ec00, &pos); index != ~0u; index = SbvNextEx(0, &pos)) {
        tls_0.sets_e298[index] = AllocateVector(MEMPOOL_HASH);
        tls_0.sets_e29c[index] = AllocateVector(MEMPOOL_HASH);
        tls_0.sets_e2a0[index] = AllocateVector(MEMPOOL_HASH);

        unsigned list = index;
        if (list >= ListCount(&tls_0))
            list = tls_0.moreLists[list - ListCount(&tls_0)].index;
        SymNode *node = tls_0.lists[list];
        SymNode *outer = 0;                 // the node whose members are being read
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
                SetBit(tls_0.sets_e29c[index], sym->number);
                do {
                    SetBit(tls_0.sets_e2a0[index], sym->number);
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

    if (SbvCount(tls_0.set_ebf8) < 350)
        tls_0.set_e2a4 = NewVector();
    else
        tls_0.set_e2a4 = 0;
    tls_0.set_e2a8 = NewVector();
    tls_0.set_e2ac = NewVector();
    tls_0.set_e2b0 = NewVector();
    tls_0.set_eabc = NewVector();
    tls_0.set_eac0 = NewVector();
}
#pragma optimize("", on)

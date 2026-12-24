// build: /O2
// Collect keys for user symbols that do not cover the full range of their base.
// Both sparse input sets use the same symbol table. Each has its own cursor.
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};

struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned __int64 remaining;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
    signed char pool;
};

struct tagSYM {
    char field_0[0xc];
    tagSYM *base;
    char field_10[0x10];
    unsigned long key;
    int size;
    int offset;
    char field_2c[0x38];
};
struct SymChunk {
    char header[0xc];
    tagSYM slots[32];
};
struct tagSYMTAB {
    void *field_0;
    SymChunk **keyMap;
    char field_8[0x38];
    tagBV *frameKeys;
    tagBV *field_44;
};

enum tagMEMPOOL { GdfPool = 9 };
extern __declspec(thread) tagSYMTAB *tls_11534;
extern const unsigned __int64 BIT_masks[];
extern const unsigned __int64 BIT_clear_masks[];
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);

static __forceinline tagSBV *GetOrAddNode(tagBV *result, unsigned long key)
{
    unsigned long first = key & ~63UL;
    tagSBV **link = &result->head;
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
    node = SbvAlloc(result);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetKey(tagBV *result, unsigned long key)
{
    GetOrAddNode(result, key)->bits |= BIT_masks[key & 63];
}

static __forceinline unsigned long NextKey(tagSBV *&node, unsigned __int64 &bits)
{
    if (!bits) {
        if (!node || !(node = node->next))
            return ~0UL;
        bits = node->bits;
    }
    unsigned long word, add, index;
    if ((unsigned long)bits) {
        add = 0;
        word = (unsigned long)bits;
    } else {
        add = 32;
        word = (unsigned long)(bits >> 32);
    }
    unsigned long key;
    if (!_BitScanForward(&index, word)) {
        key = ~0UL;
    } else {
        index += add;
        key = node->firstBit + index;
        bits &= BIT_clear_masks[key & 63];
    }
    return key;
}

static __forceinline void Collect(tagBV *result, tagBV *input)
{
    tagSBVNEXTPOS pos;
    unsigned long key = SbvNextEx(input, &pos);
    if (key == ~0UL)
        return;
    tagSBV *node = pos.node;
    unsigned __int64 bits = pos.remaining;
    do {
        tagSYM *sym = &tls_11534->keyMap[key >> 5]->slots[key & 31];
        tagSYM *base = sym->base;
        if (base != sym && (sym->offset > base->offset ||
                (int)((unsigned)sym->size + sym->offset) < (int)((unsigned)base->size + base->offset)))
            SetKey(result, sym->key);
        key = NextKey(node, bits);
    } while (key != ~0UL);
}

// @ 0x1009ba10 open 85% layout: sparse insertion and end-of-node branches are out of line in the original
tagBV *GdfCalcUserNonEquivBaseSyms(tagMEMPOOL)
{
    tagBV *result = BvAllocPbv(GdfPool);
    result->pool = GdfPool;
    Collect(result, tls_11534->frameKeys);
    Collect(result, tls_11534->field_44);
    return result;
}

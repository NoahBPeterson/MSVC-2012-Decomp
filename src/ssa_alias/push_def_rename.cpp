// build: /O2
// A new definition on a rename stack.
#include "decls.h"

// The compiler's thread block; the members stand at their offsets.
struct ThreadState {
    char field_0[8];
    MEMALLO memory;                                     // 0x8
    char field_3b4[0x450 - 0x3b4];
    VectorPools vectors;                                // 0x450
    char field_5c8[0x11484 - 0x5c8];
    tagOPTRENAME **renames;                             // 0x11484, by definition number
    int *values;                                        // 0x11488, definition number -> hash value
    char field_1148c[0x114a8 - 0x1148c];
    unsigned capacity;                                  // 0x114a8
    char field_114ac[0x114b8 - 0x114ac];
    int hasParts;                                       // 0x114b8, parts of a symbol are renamed with it
    char field_114bc[0x114dc - 0x114bc];
    unsigned lastNumber;                                // 0x114dc, the last definition number
};
extern __declspec(thread) ThreadState tls_0;

// getmem (0x10128440), inlined; the first test compares the size in memory.
static __forceinline char *PoolAllocChecked(int index, unsigned size)
{
    MEMALLO *m = &tls_0.memory;
    pool_header *h = &m->pools[index];
    size = (size + 7) & ~7u;
    if (size <= *(volatile unsigned *)&h->spareLeft) {
        char *p = h->spare;
        h->spare = p + size;
        h->spareLeft -= size;
        return p;
    }
    if (size <= h->left) {
        char *p = h->next;
        h->next = p + size;
        h->left -= size;
        return p;
    }
    if (size > 0xff8) {
        pool *b = (pool *)p2malloc(size + 8);
        if (h->blocks) {
            b->next = h->blocks->next;
            h->blocks->next = b;
            h->spareLeft = 0;
        } else {
            h->blocks = b;
            b->next = 0;
            h->left = 0;
        }
        b->size = size;
        b++;
        memset(b, 0, size & ~3u);
        return (char *)b;
    }
    pool *b = MEMALLO::GetPool();
    char *data = (char *)(b + 1);
    if (0xff8 - size < h->left) {
        b->next = h->blocks->next;
        h->blocks->next = b;
        h->spareLeft = b->size - size;
        memset(data, 0, b->size & ~3u);
        h->spare = data + size;
        return data;
    }
    b->next = h->blocks;
    h->spareLeft = h->left;
    h->spare = h->next;
    h->blocks = b;
    h->next = data;
    h->left = b->size - size;
    memset(data, 0, b->size & ~3u);
    h->next += size;
    return data;
}


static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_0.vectors.first[pool];
    if (node) {
        tls_0.vectors.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_0.vectors.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_0.vectors.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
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

static __forceinline unsigned Capacity()
{
    unsigned *capacity = &tls_0.capacity;
    __assume(capacity != 0);
    return *capacity;
}

// SsaOptPushDef (0x10158480), inlined.
static __forceinline void PushDef(Tuple *t, SSA_CONTEXT context, Tuple *leaf, int hash)
{
    if (context == SSA_CONTEXT_ONE && !(leaf->flags & 1) && t->kind != 0x17) {
        Tuple *def = leaf->ud_link;
        if (def && (def->ssaKind != 2 || def->ud_link->opcode != 0x529))
            leaf->ud_link = 0;
    }
    if (!leaf->ssaKind) {
        ++tls_0.lastNumber;
        leaf->set_ssa_DefNo(tls_0.lastNumber);
        leaf->ssaKind = context;
        if (context == SSA_CONTEXT_TWO)
            leaf->ud_link = t;
        if (tls_0.lastNumber >= tls_0.capacity)
            SsaRealloc(Capacity(), 1);
    }
    tls_0.values[leaf->defNo] = hash;
}

inline void Tuple::set_ssa_DefNo(unsigned value)
{
    defNo = value;
}

// @ 0x1005dbf0 open 86% regalloc: with frame align on and layout 0,7,8,9,10,12,14,15,20,22,23,26,35,37,21,27,28,34,24,25,1,2,3,4,5,6,29,30,31,32,33,36,13,16,18,19,11/17 the instructions line up; the original keeps leaf in edi and hash in ebx throughout, and the fresh entry (esi) apart from ren (edx, with a slot), which c2 merges here in every spelling (constructor, operator new, a second variable, ?:); the thread block then leaves esi for a slot. 700 register and priority sets leave over 150 instructions different
tagOPTRENAME *SsaOptPushDefRename(Tuple *t, SSA_CONTEXT context, Tuple *leaf, int hash, tagBLOCK *block)
{
    PushDef(t, context, leaf, hash);
    tagBV *inUse;
    tagOPTRENAME **stack = &SsaObtainStackAndBv(t, leaf, &inUse)[hash];
    tagOPTRENAME *old = *stack;
    tagOPTRENAME *ren = (tagOPTRENAME *)PoolAllocChecked(MEMPOOL_18, sizeof(tagOPTRENAME));
    ren->def = leaf;
    ren->prev = old;
    ren->state = 1;
    ren->hash = hash;
    ren->block = block;
    ren->uses = 0;
    if (tls_0.hasParts)
        ren = SsaOptMaintainAssociateSet(leaf, t, hash, ren, old, block);
    tagOPTRENAME *below = *stack;
    ren->prev = below;
    *stack = ren;
    GetOrAddNode(inUse, hash)->bits |= BIT_masks[hash & 63];
    if (t->opcode == 0x529)
        ren->killActions = below->killActions;
    tls_0.renames[leaf->defNo] = ren;
    return ren;
}

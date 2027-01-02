// The vectors of forward edges, and the end of the partial definitions in a block.
#include "decls.h"
#include "context.h"

struct SsaDefUses {
    int field_0;                                        // 0x0
    unsigned count;                                     // 0x4, forward edges of this definition
    char *vect;                                         // 0x8
};

// PoolAlloc of decls.h with its last part arranged for this function. The arm that makes the new block the current one
// stands first: then c2 shares the end of the other arm with the block of its own size. `data` is computed in each arm,
// which keeps 0xff8 in a register up to its compare, and spareLeft is set after blocks, for the order of the stores.
static __forceinline char *PoolAlloc2(int index, unsigned size)
{
    MEMALLO *m = &((MEMALLO &)*tlsContext.pools);
    pool_header *h = &m->pools[index];
    size = (size + 7) & ~7u;
    if (size <= h->spareLeft) {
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
    char *data;
    if (0xff8 - size >= h->left) {
        data = (char *)(b + 1);
        b->next = h->blocks;
        h->spare = h->next;
        h->blocks = b;
        h->spareLeft = h->left;
        h->next = data;
        h->left = b->size - size;
        memset(data, 0, b->size & ~3u);
        h->next += size;
        return data;
    }
    data = (char *)(b + 1);
    b->next = h->blocks->next;
    h->blocks->next = b;
    h->spareLeft = b->size - size;
    memset(data, 0, b->size & ~3u);
    h->spare = data + size;
    return data;
}

// @ 0x10169170 forced 0,1,2,4,5,16,17,18,6,11,12,15,3,13,14,7,8,10/9; frame align on; ftail L9#1 off; reg t386 eax; reg t387 eax; reg t393 ecx
void SsaAllocateForwardVects()
{
    for (unsigned i = 0; i <= tlsContext.lastDefinition; ++i) {
        SsaDefUses &v = tlsContext.uses[i];
        unsigned n = v.count;
        if (n) {
            v.count = ++n;
            // The reference makes the table the base register of the store, and the offset of the element its index.
            SsaDefUses *&vects = tlsContext.uses;
            vects[i].vect = PoolAlloc2(0x1a, n * 8);
        }
    }
}

static __forceinline unsigned long NextSetPos(BitWord bits)
{
    unsigned long low = (unsigned long)bits;
    unsigned long word, base;
    if (low) {
        base = 0;
        word = low;
    } else {
        base = 32;
        word = (unsigned long)(bits >> 32);
    }
    unsigned long offset;
    if (_BitScanForward(&offset, word))
        return offset + base;
    return ~0UL;
}

// NextBit of decls.h, with the test for no bit where this function has it.
static __forceinline unsigned long NextBit2(tagSBV *&node, BitWord &bits)
{
    if (!bits) {
        if (!node)
            return ~0UL;
        node = node->next;
        if (!node)
            return ~0UL;
        bits = node->bits;
    }
    unsigned long bit = NextSetPos(bits);
    if (bit != ~0UL) {
        bit += node->firstBit;
        bits &= BIT_clear_masks[bit & 63];
    }
    return bit;
}

static __forceinline unsigned long NextBit3(tagSBV *&node, BitWord &bits)
{
    unsigned long bit = NextBit2(node, bits);
    __assume(bit == ~0UL || node != 0);
    return bit;
}

// @ 0x1008eeb0 forced 0,1,2,3,4,5,6,8,10,23,28,29,31,32,34,35,36,37,38,24,26,25,11,12,13,14,15,16,21,30,9,17,19,22,27,20~,18,33/7; frame align pad; reg _i$1 ecx; reg t449 ecx; order 1 5 < 6 < 3
void SsaLoptTerminatePartials(tagBLOCK *block)
{
    tagSBVNEXTPOS pos;
    unsigned long i = SbvNextEx(tlsContext.stacksInUse, &pos);
    if (i == ~0UL)
        return;
    BitWord bits = pos.remaining;
    tagSBV *node = pos.node;
    for (; i != ~0UL; i = NextBit3(node, bits)) {
        tagOPTRENAME *ren = tlsContext.killsBySymbol[i];
        Tuple *def = ren->def;
        if (def->ssaKind != 1) {
            tagSYM *sym = UnaliasedScalarSym(def);
            if (sym->base != sym && !IsWholeReg(sym))
                SsaOptInsertRho(def, block->last, ren, block);
        }
    }
}

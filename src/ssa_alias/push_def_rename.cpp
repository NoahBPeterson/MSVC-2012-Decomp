// build: ltcg /O2
// A new definition on a rename stack.
#include "decls.h"

// The compiler's thread block; the members stand at their offsets.
struct ThreadState {
    char field_0[8];
    MEMALLO memory;                                     // 0x8
    char field_3b4[0x450 - 0x3b4];
    VectorPools vectors;                                // 0x450
    char field_5c8[0x11460 - 0x5c8];
    tagOPTRENAME **stacks[3];                           // 0x11460, the rename stacks,
    int field_1146c[2];
    tagBV *stacksInUse[3];                              // 0x11474, and which of them are in use
    int field_11480;
    tagOPTRENAME **renames;                             // 0x11484, by definition number
    int *values;                                        // 0x11488, definition number -> hash value
    char field_1148c[0x114a8 - 0x1148c];
    unsigned capacity;                                  // 0x114a8
    char field_114ac[0x114b8 - 0x114ac];
    int renamesParts;                                   // 0x114b8, parts of a symbol are renamed with it
    char field_114bc[0x114dc - 0x114bc];
    unsigned lastNumber;                                // 0x114dc, the last definition number
};
__declspec(thread) ThreadState tls_0;                   // defined here, so that the link knows the offsets in it

// ---- which operands are renamed ----

// volatile: the original reads the symbol again after the test of its base.
static __forceinline tagSYM *SymOf(Tuple *leaf)
{
    return *(tagSYM *volatile *)&leaf->sym;
}

// Whether nothing but its own name can touch the operand.
static __forceinline bool IsUnaliased(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (NoCodeGenPass)
        return kind == 1 || kind == 2 && (leaf->sym->field_44 & 4);
    if (kind == 1)
        return true;
    if (kind != 2 || leaf->sym->base->field_10)
        return false;
    tagSYM *sym = SymOf(leaf);
    return (Read_kind(sym) == 4 || Read_kind(sym) == 3 || Read_kind(sym) == 5 || Read_kind(sym) == 6)
        && (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}

// SsaObtainStackAndBv (0x1005df70), from rename_t155.cpp. It is here because the callers rely on what it does not do: it
// keeps no pointer to bvOut, so a store on the stack it returns cannot change what it stored there.
__declspec(noinline) tagOPTRENAME **SsaObtainStackAndBv(Tuple *instr, Tuple *leaf, tagBV **bvOut)
{
    tagOPTRENAME **stacks;
    tagBV *inUse;
    if (IsUnaliased(leaf)) {
        stacks = tls_0.stacks[1];
        inUse = tls_0.stacksInUse[0];
    } else if (leaf->flags & 1) {
        stacks = tls_0.stacks[2];
        inUse = tls_0.stacksInUse[2];
    } else if (leaf->kind == 2 || leaf->kind == 6) {
        stacks = tls_0.stacks[0];
        inUse = tls_0.stacksInUse[1];
    } else if (leaf->kind == 5) {
        stacks = tls_0.stacks[2];
        inUse = tls_0.stacksInUse[2];
    } else if (instr->flags & 8) {
        stacks = tls_0.stacks[0];
        inUse = tls_0.stacksInUse[1];
    } else {
        stacks = tls_0.stacks[2];
        inUse = tls_0.stacksInUse[1];
    }
    *bvOut = inUse;
    return stacks;
}

// getmem (0x10128440), inlined, for a new entry of a rename stack. It hands the entry out twice, as its result and in
// record: the caller fills the entry through the one while the other may already be exchanged for the head of a set. With
// one variable for both c2 stores ren once in each way through the pool, and the original once behind them.
// volatile: the original compares spareLeft in memory and also subtracts from it there.
static __forceinline tagOPTRENAME *NewRename(char *&record)
{
    const unsigned size = sizeof(tagOPTRENAME);
    pool_header *h = &tls_0.memory.pools[MEMPOOL_18];
    if (size <= *(volatile unsigned *)&h->spareLeft) {
        record = h->spare;
        h->spare = record + size;
        h->spareLeft -= size;
        return (tagOPTRENAME *)record;
    }
    unsigned left = h->left;
    if (size <= left) {
        record = h->next;
        h->next = record + size;
        h->left = left - size;
        return (tagOPTRENAME *)record;
    }
    pool *b = MEMALLO::GetPool();
    if (0xff8 - size >= h->left) {
        // The new block has more room left than the current one: it becomes the current one.
        b->next = h->blocks;
        h->spareLeft = h->left;
        h->spare = h->next;
        h->blocks = b;
        record = (char *)(b + 1);
        h->next = record;
        h->left = b->size - size;
        memset(record, 0, b->size & ~3u);
        h->next += size;
        return (tagOPTRENAME *)record;
    }
    b->next = h->blocks->next;
    h->blocks->next = b;
    record = (char *)(b + 1);
    h->spareLeft = b->size - size;
    memset(record, 0, b->size & ~3u);
    h->spare = record + size;
    return (tagOPTRENAME *)record;
}

// SbvAlloc, inlined: a node from the free list of the set's pool; an empty list is filled with nine new ones.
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

// The part of a bit set that holds a bit; a new one is put in at its place when there is none.
static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    tagSBV **link = &bv->head;
    unsigned long first = bit & ~63UL;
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

// The assertion keeps this read apart from the comparison in front of it.
static __forceinline unsigned Capacity()
{
    unsigned *capacity = &tls_0.capacity;
    __assume(capacity != 0);
    return *capacity;
}

// The next definition number. With the assertion c2 counts in memory and reads the result back, as the original does.
static __forceinline unsigned NextNumber()
{
    unsigned *lastNumber = &tls_0.lastNumber;
    __assume(lastNumber != 0);
    ++*lastNumber;
    return *lastNumber;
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
        leaf->defNo = NextNumber();
        leaf->ssaKind = context;
        if (context == SSA_CONTEXT_TWO)
            leaf->ud_link = t;
        if (tls_0.lastNumber >= tls_0.capacity)
            SsaRealloc(Capacity(), 1);
    }
    tls_0.values[leaf->defNo] = hash;
}

// The rename stack of a hash value. The assertion makes the stacks a value of its own, as the registers of the original
// need it.
static __forceinline tagOPTRENAME **StackOf(tagOPTRENAME **stacks, int hash)
{
    __assume(stacks != 0);
    return &stacks[hash];
}

// Records in leaf a new definition of its symbol and pushes an entry for it on the symbol's rename stack.
// @ 0x1005dbf0 forced 0,1,2,3,4,5,27,37,30,7,8,9,10,11,12,13,14,15,16,25,26,17,18,19,31,32,34,35,36,38,20,21,22,23,24,33,6,28,40,39/29; lines docs/forced/1005dbf0.txt
tagOPTRENAME *SsaOptPushDefRename(Tuple *t, SSA_CONTEXT context, Tuple *leaf, int hash, tagBLOCK *block)
{
    PushDef(t, context, leaf, hash);
    tagBV *inUse;
    tagOPTRENAME **stack = StackOf(SsaObtainStackAndBv(t, leaf, &inUse), hash);
    tagOPTRENAME *old = *stack;
    char *record;
    tagOPTRENAME *ren = NewRename(record);
    tagOPTRENAME *fresh = (tagOPTRENAME *)record;
    fresh->def = leaf;
    fresh->state = 1;
    fresh->hash = hash;
    fresh->block = block;
    fresh->prev = old;
    fresh->uses = 0;
    if (tls_0.renamesParts)
        ren = SsaOptMaintainAssociateSet(leaf, t, hash, fresh, old, block);
    tagOPTRENAME *below = *stack;
    ren->prev = below;
    *stack = ren;
    GetOrAddNode(inUse, hash)->bits |= BIT_masks[hash & 63];
    if (t->opcode == 0x529)
        ren->killActions = below->killActions;
    tls_0.renames[leaf->defNo] = ren;
    return ren;
}

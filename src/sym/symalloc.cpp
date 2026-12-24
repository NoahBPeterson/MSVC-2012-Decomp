// build: /O2
// Back-end symbol keys: every symbol of a function's table has a key, handed out in blocks of 32.
#include <string.h>

// The bit-vector declarations this file uses, as src/bitvect/storage.h has them.
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
char *getmem(unsigned pool, unsigned bytes);

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    union {
        BitWord *words;
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};

// A back-end symbol, 0x64 bytes.
struct tagSYM {
    char field_0[0x20];
    unsigned long key;                      // +0x20: the symbol's number in its function
    char field_24[8];
    tagSYM *nextFree;                       // +0x2c: the next free symbol of its class
    char field_30[0x64 - 0x30];
};

// A block of 32 symbols whose keys follow each other.
struct tagSYMPOOL {
    tagSYMPOOL *next;                       // +0: the block made after this one
    tagSYM *free;                           // +4: the first slot not handed out
    tagSYM *end;                            // +8: one past the last slot
    tagSYM slots[32];                       // +0xc
};

// The symbol table of the function being compiled.
struct tagBESYMTAB {
    unsigned long nextKey;                  // +0: the first key of the next block
    tagSYMPOOL **blocks;                    // +4: the block of each 32 keys (SymKeyToSym)
    tagSYMPOOL **blocksEnd;                 // +8: past the last one
    tagSYMPOOL **blocksLimit;               // +0xc: past the room for them
    tagSYMPOOL *firstPool;                  // +0x10
    tagSYMPOOL *lastPool;                   // +0x14
    tagSYMPOOL *framePool;                  // +0x18: the block locals, parameters and views come from
    tagSYMPOOL *globalPool;                 // +0x1c: globals
    tagSYMPOOL *hashPool;                   // +0x20: the optimiser's value temporaries, none until the first
    tagSYMPOOL *tempPool;                   // +0x24: temporaries
    tagSYMPOOL *otherPool;                  // +0x28: labels, functions and the rest
    tagSYM *freeTemps;                      // +0x2c: freed symbols, the last freed first
    tagSYM *freeFrame;                      // +0x30
    tagSYM *freeGlobals;                    // +0x34
    tagSYM *freeOther;                      // +0x38
    tagSYM *dummy;                          // +0x3c: SymInit's symbol with key 0
    tagBV *frameKeys;                       // +0x40: the keys of the frame symbols
    tagBV *globalKeys;                      // +0x44: the keys of the globals
};

// The compiling thread's state, from offset 8 of its thread-local block.
struct CContext {
    char field_0[0x448];
    VectorPools pools;                      // +0x448
    char field_67c[0x1152c - 0x448 - sizeof(VectorPools)];
    tagBESYMTAB *symtab;                    // +0x1152c (thread offset 0x11534): the current function's table
};
extern __declspec(thread) CContext tls_8;

// A new block of 32 symbols with the next 32 keys, appended to the table's list and to its key map.
// @ 0x10093a80 forced 0,1,2,3,5,7,8,6,4
tagSYMPOOL *__fastcall SymAllocPool()
{
    tagSYMPOOL *pool = (tagSYMPOOL *)getmem(0, sizeof(tagSYMPOOL));
    pool->next = 0;
    pool->free = pool->slots;
    pool->end = pool->slots + 32;
    for (tagSYM *s = pool->free; s < pool->end; s++) {
        CContext *state = &tls_8;  // keeps the original's `add esi, 8` (docs/codegen.md, thread-local state)
        __assume(state != 0);
        tagBESYMTAB *t = state->symtab;
        s->key = t->nextKey++;
    }

    tagBESYMTAB *tab = tls_8.symtab;
    if (tab->blocksEnd == tab->blocksLimit) {
        int count = tab->blocksLimit - tab->blocks;
        tagSYMPOOL **blocks = (tagSYMPOOL **)getmem(0, count * 2 * sizeof(tagSYMPOOL *));
        memcpy(blocks, tls_8.symtab->blocks, count * sizeof(tagSYMPOOL *));
        tls_8.symtab->blocks = blocks;
        tls_8.symtab->blocksEnd = tls_8.symtab->blocks + count;
        tls_8.symtab->blocksLimit = tls_8.symtab->blocks + count * 2;
    }
    if (tls_8.symtab->firstPool == 0)
        tls_8.symtab->firstPool = pool;
    else
        tls_8.symtab->lastPool->next = pool;
    tls_8.symtab->lastPool = pool;
    tab = tls_8.symtab;            // the table is read once more for the map's end
    *tab->blocksEnd++ = pool;
    return pool;
}

// The bit vectors' SbvAlloc and SbvSetBit (src/bitvect/nodes.cpp), which the original's profile inlined into SymAlloc:
// both into the frame case, SbvSetBit alone into the global case.
tagSBV *__fastcall SbvAlloc(tagBV *bv);

static __forceinline tagSBV *InlineSbvAlloc(tagBV *bv)
{
    int pool = bv->pool;
    CContext *context = &tls_8;
    __assume(context != 0);
    tagSBV *node = context->pools.first[pool];
    if (node) {
        context->pools.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        context->pools.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        context->pools.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

// Sets one bit, adding its chunk where the sorted list lacks it.
static __forceinline void InlineSbvSetBit(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node && node->firstBit < first) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->firstBit != first) {
        node = InlineSbvAlloc(bv);
        node->firstBit = first;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 63];
}

static __forceinline void SbvSetBitCallAlloc(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node && node->firstBit < first) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->firstBit != first) {
        node = SbvAlloc(bv);
        node->firstBit = first;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 63];
}

// SymAlloc's body; inlined, its returns all meet in one variable, as in the original.
static __forceinline tagSYM *AllocSlot(unsigned char kind)
{
    tagSYM *s;
    unsigned long key;
    // The original tests kind 3 ahead of the jump table (its profile did); written out here.
    unsigned value = kind;
    if (value != 3) {
        switch (value) {
        case 0: case 1: case 2: case 6:
            break;
        case 4: case 5: case 13: {
            CContext *context = &tls_8;
            __assume(context != 0);
            s = tls_8.symtab->freeFrame;
            if (s) {
                context->symtab->freeFrame = s->nextFree;
                key = s->key;
                memset(s, 0, sizeof(tagSYM));
                s->key = key;
            } else {
                if (context->symtab->framePool->free >= context->symtab->framePool->end)
                    context->symtab->framePool = SymAllocPool();
                s = context->symtab->framePool->free++;
            }
            InlineSbvSetBit(context->symtab->frameKeys, s->key);
            return s;
        }
        case 7: case 8:
            s = tls_8.symtab->freeGlobals;
            if (s) {
                tls_8.symtab->freeGlobals = s->nextFree;
                key = s->key;
                memset(s, 0, sizeof(tagSYM));
                s->key = key;
            } else {
                if (tls_8.symtab->globalPool->free >= tls_8.symtab->globalPool->end)
                    tls_8.symtab->globalPool = SymAllocPool();
                s = tls_8.symtab->globalPool->free++;
            }
            SbvSetBitCallAlloc(tls_8.symtab->globalKeys, s->key);
            return s;
        case 9: case 10: case 11:
            s = tls_8.symtab->freeOther;
            if (s) {
                tls_8.symtab->freeOther = s->nextFree;
                key = s->key;
                memset(s, 0, sizeof(tagSYM));
                s->key = key;
            } else {
                if (tls_8.symtab->otherPool->free >= tls_8.symtab->otherPool->end)
                    tls_8.symtab->otherPool = SymAllocPool();
                s = tls_8.symtab->otherPool->free++;
            }
            return s;
        case 15:
            if (!tls_8.symtab->hashPool || tls_8.symtab->hashPool->free >= tls_8.symtab->hashPool->end)
                tls_8.symtab->hashPool = SymAllocPool();
            s = tls_8.symtab->hashPool->free++;
            return s;
        default:
            __assume(0);
        }
    }
    s = tls_8.symtab->freeTemps;
    if (s) {
        tls_8.symtab->freeTemps = s->nextFree;
        key = s->key;
        memset(s, 0, sizeof(tagSYM));
        s->key = key;
    } else {
        if (tls_8.symtab->tempPool->free >= tls_8.symtab->tempPool->end)
            tls_8.symtab->tempPool = SymAllocPool();
        s = tls_8.symtab->tempPool->free++;
    }
    return s;
}

// A cleared symbol of the class that `kind` belongs to: the one freed last, or the next slot of the class's block
// (a new block of 32 keys when it is used up). Frame symbols and globals are entered in their key sets.
// @ 0x100a8c60 open 89% layout: built with a profile. The bit vector helpers are written inline here because `inline` lines are refused under counts; still different: the original computes the pool's address in the context again at each use, takes the block refills and the global reuse path out of line, and picks other registers in the global case
tagSYM *__fastcall SymAlloc(unsigned char kind)
{
    tagSYM *s = AllocSlot(kind);
    return s;
}

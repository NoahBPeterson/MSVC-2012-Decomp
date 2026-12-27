// SsaDeriveDomTree (ssa_core.obj): walks the flow graph depth first and links each block to its dominator.
// build: ltcg
#include "context.h"

struct tagBV {
    unsigned __int64 *words;                        // 0x00
    unsigned char pool;                             // 0x04
    unsigned char field_5[3];
};

struct tagARC {
    tagARC *nextOut;                                // 0x00
    tagARC *nextIn;                                 // 0x04
    struct tagBLOCK *source;                        // 0x08
    struct tagBLOCK *destination;                   // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;                                 // 0x00
    tagBLOCK *prev;                                 // 0x04
    tagARC *incoming;                               // 0x08
    tagARC *outgoing;                               // 0x0c
    char field_10[8];                               // 0x10
    int flags;                                      // 0x18
    char field_1c[0x50];                            // 0x1c
    void *field_6c;                                 // 0x6c
    int field_70;                                   // 0x70
    tagBLOCK *dominator;                            // 0x74
    int field_78;
    int field_7c;                                   // 0x7c
    int field_80;                                   // 0x80
    char field_84[0x18];                            // 0x84
    tagBV *dominators;                              // 0x9c
    char field_a0[0x18];                            // 0xa0
    int number;                                     // 0xb8
};

struct SSABLKLIST {
    tagBLOCK *block;                                // 0x00
    SSABLKLIST *next;                              // 0x04
};

// A node taken from the free list of the block's own pool list, or a fresh 8-byte one.
struct BvNode {
    BvNode *next;                                   // 0x00
    unsigned char pool;                             // 0x04
    unsigned char field_5[3];
};

// Gives the address away, so that c2 reads the fields again after each store through a pointer, as the original does.
CContext *ThisThread()
{
    return &tlsContext;
}

extern const unsigned __int64 BIT_masks[];

struct pool;
struct MEMALLO {
    static pool *__fastcall GetPool();
};
char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *dst, int value, unsigned n);
#pragma intrinsic(memset)

struct Chunk {
    char *next;                     // 0x00
    int size;                       // 0x04
    char data[1];                   // 0x08
};

// volatile: the original reads the entry again at every use.
static __forceinline tagBLOCK *PathBlock(int i)
{
    tagBLOCK *block = *(tagBLOCK *volatile *)&tlsContext.tls_114d0[i];
    return block;
}

// @ 0x10084cf0 forced frame align on; speed off; counts entry=1000000 fill L6#1=1/0 L18#1=1/9 L20#1=100/240 L24#1=100/267 L32#1=1/0 L36#1=100/5556 L43#1=1/0 L68#1=1/1 L72#1=100/2950 L74#1=100/35730; reg t614 edx; reg t631 eax; reg t632 eax; reg t637 ecx
void __fastcall SsaDeriveDomTree(tagBLOCK *block)
{
    tlsContext.byNumber[block->number] = block;
    block->dominator = 0;
    block->field_70 = 0;
    BvNode *node = ((BvNode *&)tlsContext.freeVectors[0x16]);
    if (node) {
        ((BvNode *&)tlsContext.freeVectors[0x16]) = node->next;
        node->next = 0;
    } else {
        node = (BvNode *)getmem(0x16, 8);
    }
    node->pool = 0x16;
    block->flags |= 1;
    block->field_6c = node;
    block->field_7c = 0;
    block->field_80 = 0;

    if (*(volatile int *)&tlsContext.pathLength) {
        int i = tlsContext.pathLength - 1;
        if (i >= 0) {
            unsigned __int64 *words = block->dominators->words;
            do {
                unsigned number = PathBlock(i)->number;
                if (words[number >> 6] & BIT_masks[number & 0x3f]) {
                    block->dominator = tlsContext.tls_114d0[i];
                    ++tlsContext.tls_114d0[i]->field_70;
                    tagBLOCK *parent = tlsContext.tls_114d0[i];
                    char *result;                   // 16 zero bytes of the pool
                    SSABLKLIST *child;
                    unsigned left2 = ((unsigned &)tlsContext.pools[0x72]);
                    unsigned left;
                    if (left2 >= 0x10) {
                        result = ((char *&)tlsContext.pools[0x71]);
                        ((char *&)tlsContext.pools[0x71]) = result + 0x10;
                        ((unsigned &)tlsContext.pools[0x72]) = left2 - 0x10;
                    } else if ((left = ((unsigned &)tlsContext.pools[0x70])) >= 0x10) {
                        result = ((char *&)tlsContext.pools[0x6f]);
                        ((char *&)tlsContext.pools[0x6f]) = result + 0x10;
                        ((unsigned &)tlsContext.pools[0x70]) = left - 0x10;
                    } else {
                        Chunk *chunk = (Chunk *)MEMALLO::GetPool();
                        result = chunk->data;
                        if (((unsigned &)tlsContext.pools[0x70]) > 0xfe8) {
                            chunk->next = *(char **)((char *&)tlsContext.pools[0x6e]);
                            *(char **)((char *&)tlsContext.pools[0x6e]) = (char *)chunk;
                            ((unsigned &)tlsContext.pools[0x72]) = chunk->size - 0x10;
                            memset(result, 0, chunk->size & ~3);
                            ((char *&)tlsContext.pools[0x71]) = result + 0x10;
                        } else {
                            chunk->next = ((char *&)tlsContext.pools[0x6e]);
                            char *rest = ((char *&)tlsContext.pools[0x6f]);    // the old chunk
                            left = ((unsigned &)tlsContext.pools[0x70]);
                            ((char *&)tlsContext.pools[0x71]) = rest;
                            ((char *&)tlsContext.pools[0x6e]) = (char *)chunk;
                            ((unsigned &)tlsContext.pools[0x72]) = left;
                            ((char *&)tlsContext.pools[0x6f]) = result;
                            ((unsigned &)tlsContext.pools[0x70]) = chunk->size - 0x10;
                            memset(result, 0, chunk->size & ~3);
                            ((char *&)tlsContext.pools[0x6f]) += 0x10;
                        }
                    }
                    child = (SSABLKLIST *)result;
                    child->block = block;
                    child->next = tlsContext.children[parent->number];
                    tlsContext.children[parent->number] = child;
                    break;
                }
            } while (--i >= 0);
        }
    }

    for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut) {
        tagBLOCK *next = arc->destination;
        if (!(next->flags & 1)) {
            tlsContext.tls_114d0[tlsContext.pathLength] = block;
            ++tlsContext.pathLength;
            SsaDeriveDomTree(next);
            tlsContext.byNumber[block->number] = block;
            --tlsContext.pathLength;
        }
    }
}

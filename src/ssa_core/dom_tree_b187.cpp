// SsaDeriveDomTree (ssa_core.obj): walks the flow graph depth first and links each block to its dominator.
// build: ltcg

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

struct DomTreeNode {
    tagBLOCK *block;                                // 0x00
    DomTreeNode *next;                              // 0x04
};

// A node taken from the free list of the block's own pool list, or a fresh 8-byte one.
struct BvNode {
    BvNode *next;                                   // 0x00
    unsigned char pool;                             // 0x04
    unsigned char field_5[3];
};

struct ThreadBlock {
    char field_0[0x1c0];
    char *chunks;                   // 0x1c0: the pool's blocks of memory
    char *next;                     // 0x1c4: the free part of the newest one
    unsigned left;                  // 0x1c8
    char *next2;                    // 0x1cc: and of another
    unsigned left2;                 // 0x1d0
    char field_1d4[0x620 - 0x1d4];
    BvNode *freeNodes;              // 0x620
    char field_624[0x114d0 - 0x624];
    tagBLOCK **path;                // 0x114d0: the blocks from the root to here
    int pathLength;                 // 0x114d4
    char field_114d8[0x14];
    tagBLOCK **field_114ec;         // by block number
    DomTreeNode **children;         // 0x114f0: of the dominator tree, by block number
};
__declspec(thread) ThreadBlock tls_block;
// Gives the address away, so that c2 reads the fields again after each store through a pointer, as the original does.
ThreadBlock *ThisThread()
{
    return &tls_block;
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
    tagBLOCK *block = *(tagBLOCK *volatile *)&tls_block.path[i];
    return block;
}

// @ 0x10084cf0 forced frame align on; speed off; counts entry=1000000 fill L6#1=1/0 L18#1=1/9 L20#1=100/240 L24#1=100/267 L32#1=1/0 L36#1=100/5556 L43#1=1/0 L68#1=1/1 L72#1=100/2950 L74#1=100/35730; reg t614 edx; reg t631 eax; reg t632 eax; reg t637 ecx
void __fastcall SsaDeriveDomTree(tagBLOCK *block)
{
    tls_block.field_114ec[block->number] = block;
    block->dominator = 0;
    block->field_70 = 0;
    BvNode *node = tls_block.freeNodes;
    if (node) {
        tls_block.freeNodes = node->next;
        node->next = 0;
    } else {
        node = (BvNode *)getmem(0x16, 8);
    }
    node->pool = 0x16;
    block->flags |= 1;
    block->field_6c = node;
    block->field_7c = 0;
    block->field_80 = 0;

    if (*(volatile int *)&tls_block.pathLength) {
        int i = tls_block.pathLength - 1;
        if (i >= 0) {
            unsigned __int64 *words = block->dominators->words;
            do {
                unsigned number = PathBlock(i)->number;
                if (words[number >> 6] & BIT_masks[number & 0x3f]) {
                    block->dominator = tls_block.path[i];
                    ++tls_block.path[i]->field_70;
                    tagBLOCK *parent = tls_block.path[i];
                    char *result;                   // 16 zero bytes of the pool
                    DomTreeNode *child;
                    unsigned left2 = tls_block.left2;
                    unsigned left;
                    if (left2 >= 0x10) {
                        result = tls_block.next2;
                        tls_block.next2 = result + 0x10;
                        tls_block.left2 = left2 - 0x10;
                    } else if ((left = tls_block.left) >= 0x10) {
                        result = tls_block.next;
                        tls_block.next = result + 0x10;
                        tls_block.left = left - 0x10;
                    } else {
                        Chunk *chunk = (Chunk *)MEMALLO::GetPool();
                        result = chunk->data;
                        if (tls_block.left > 0xfe8) {
                            chunk->next = *(char **)tls_block.chunks;
                            *(char **)tls_block.chunks = (char *)chunk;
                            tls_block.left2 = chunk->size - 0x10;
                            memset(result, 0, chunk->size & ~3);
                            tls_block.next2 = result + 0x10;
                        } else {
                            chunk->next = tls_block.chunks;
                            char *rest = tls_block.next;    // the old chunk
                            left = tls_block.left;
                            tls_block.next2 = rest;
                            tls_block.chunks = (char *)chunk;
                            tls_block.left2 = left;
                            tls_block.next = result;
                            tls_block.left = chunk->size - 0x10;
                            memset(result, 0, chunk->size & ~3);
                            tls_block.next += 0x10;
                        }
                    }
                    child = (DomTreeNode *)result;
                    child->block = block;
                    child->next = tls_block.children[parent->number];
                    tls_block.children[parent->number] = child;
                    break;
                }
            } while (--i >= 0);
        }
    }

    for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut) {
        tagBLOCK *next = arc->destination;
        if (!(next->flags & 1)) {
            tls_block.path[tls_block.pathLength] = block;
            ++tls_block.pathLength;
            SsaDeriveDomTree(next);
            tls_block.field_114ec[block->number] = block;
            --tls_block.pathLength;
        }
    }
}

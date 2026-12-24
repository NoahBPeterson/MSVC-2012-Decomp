// SsaDeriveDomTree (ssa_core.obj)

// ---- SsaDeriveDomTree (ssa_core.obj) ----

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

// The SSA thread block's state, at fixed offsets from 17.00.61030.
extern __declspec(thread) char *tls_1c0;
extern __declspec(thread) char *tls_1c4;
extern __declspec(thread) int tls_1c8;
extern __declspec(thread) char *tls_1cc;
extern __declspec(thread) int tls_1d0;
extern __declspec(thread) void *tls_620;
extern __declspec(thread) tagBLOCK **tls_114d0;      // path from the root, being walked
extern __declspec(thread) unsigned tls_114d4;        // its length
extern __declspec(thread) tagBLOCK **tls_114ec;
extern __declspec(thread) DomTreeNode **tls_114f0;   // dominator-tree children, by block number

extern const unsigned __int64 BIT_masks[];

extern "C" void *__fastcall getmem(int pool, unsigned size);
extern "C" void *__fastcall GetPool();
extern "C" void *__cdecl memset(void *dst, int value, unsigned n);

// @ 0x10084cf0 open 69%
void __fastcall SsaDeriveDomTree(tagBLOCK *block)
{
    tagBLOCK *parent = block;
    tls_114ec[block->number] = block;
    block->dominator = 0;
    block->field_70 = 0;

    BvNode *node = (BvNode *)tls_620;
    if (node) {
        tls_620 = node->next;
        node->next = 0;
    } else {
        node = (BvNode *)getmem(0x16, 8);
    }
    node->pool = 0x16;
    block->flags |= 1;
    block->field_6c = node;
    block->field_7c = 0;
    block->field_80 = 0;

    if (tls_114d4 != 0) {
        for (int i = (int)tls_114d4 - 1; i >= 0; --i) {
            // FbvTestBit(block->dominators, tls_114d0[i]->number), inlined by the whole-program build
            if (block->dominators->words[(unsigned)tls_114d0[i]->number >> 6] &
                BIT_masks[tls_114d0[i]->number & 0x3f]) {
                block->dominator = tls_114d0[i];
                ++tls_114d0[i]->field_70;
                parent = tls_114d0[i];
                DomTreeNode *child;
                if (tls_1d0 >= 0x10) {
                    child = (DomTreeNode *)tls_1cc;
                    tls_1cc += 0x10;
                    tls_1d0 -= 0x10;
                } else if (tls_1c8 >= 0x10) {
                    child = (DomTreeNode *)tls_1c4;
                    tls_1c4 += 0x10;
                    tls_1c8 -= 0x10;
                } else {
                    char *chunk = (char *)GetPool();
                    DomTreeNode *fresh = (DomTreeNode *)(chunk + 8);
                    if ((unsigned)tls_1c8 > 0xfe8) {
                        *(char **)chunk = tls_1c0;
                        *(char **)tls_1c0 = chunk;
                        tls_1d0 = *(int *)(chunk + 4) - 0x10;
                        memset(fresh, 0, *(unsigned *)(chunk + 4) & 0xfffffffc);
                        tls_1cc = (char *)fresh + 0x10;
                    } else {
                        *(char **)chunk = tls_1c0;
                        tls_1cc = tls_1c4;
                        tls_1c0 = chunk;
                        tls_1d0 = tls_1c8;
                        tls_1c4 = (char *)fresh;
                        tls_1c8 = *(int *)(chunk + 4) - 0x10;
                        memset(fresh, 0, *(unsigned *)(chunk + 4) & 0xfffffffc);
                        tls_1c4 += 0x10;
                    }
                    child = fresh;
                }
                child->block = block;
                child->next = tls_114f0[parent->number];
                tls_114f0[parent->number] = child;
                break;
            }
        }
    }

    for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut) {
        tagBLOCK *child = arc->destination;
        if (child->flags & 1)
            continue;
        tls_114d0[tls_114d4++] = block;
        SsaDeriveDomTree(child);
        tls_114ec[block->number] = block;
        --tls_114d4;
    }
}

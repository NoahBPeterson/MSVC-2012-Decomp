// BtIdentifyGroup (btopt.obj): identify a group of blocks around one block.
// The btopt class layout follows src/btopt/intervals.cpp.

struct tagBLOCK;
struct tagARC;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;                        // 0
    unsigned __int64 bits;                         // 4
    tagSBV *next;                                  // 0xc
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
    unsigned char pool;
};

extern const unsigned __int64 BIT_masks[];

struct tagBLOCK {
    tagBLOCK *next;                                // 0
    char pad_4[4];
    tagARC *incoming;                              // 8
    tagARC *outgoing;                              // 0xc
    char pad_10[0xa8];
    unsigned number;                               // 0xb8
};

struct tagARC {
    tagARC *nextOut;                               // 0
    tagARC *nextIn;                                // 4
    tagBLOCK *source;                              // 8
    tagBLOCK *destination;                         // 0xc
};

tagSBV *__fastcall SbvGetOrAddNode(tagBV *, unsigned long);
void __fastcall SbvFreeList(tagBV *);
unsigned char __fastcall SbvTestAndSetBit(tagBV *, unsigned long);

class btopt {
    void *func;                                    // 0
    char field_4[0x14];
    tagBLOCK *field_18;                            // 0x18
    tagBLOCK *lastBlock;                           // 0x1c
    unsigned short field_20;                       // 0x20
    char field_22[2];
    int field_24;                                  // 0x24
    int field_28;                                  // 0x28
    int field_2c;                                  // 0x2c
    int field_30;                                  // 0x30
    char field_34[4];
    int field_38;                                  // 0x38
    char field_3c[0xc];
    int field_48;                                  // 0x48
    int field_4c;                                  // 0x4c
    char field_50[4];
    int field_54;                                  // 0x54
    int field_58;                                  // 0x58
    char field_5c[4];
    tagBV *blocks;                                 // 0x60
    int BtCheckBlock(tagBLOCK *);
    int BtIdentifyGroup(tagBLOCK *);
public:
};

static __forceinline void SbvSetBitInline(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(bv, bit);
    unsigned __int64 mask = BIT_masks[bit & 0x3f];
    node->bits |= mask;
}

// @ 0x10102c20 open 98% regalloc: with corder _targets<_found, _base<_found, _farthest<_found, _size<_branches, shrinkwrap off, speed off and counts entry=1000 fill the size is the original's (599 bytes) and two places differ: at the end of the main loop the original reloads visited before it tests b, ours on the way back to the top; and when block->next is 0 the original goes straight to result = 0, ours through the test of found. Tried: every cse, copyprop and block move switched off, a copy of visited, while/do/for forms, a barrier, prio and spill of visited, branch counts
int btopt::BtIdentifyGroup(tagBLOCK *block)
{
    field_18 = block;
    lastBlock = block;
    field_2c = 0;
    field_24 = 0;
    field_54 = 0;
    SbvFreeList(blocks);
    if (BtCheckBlock(block) == -1)
        return 0;

    int size = 2;
    int targets = 2;                               // different blocks that the group's arcs lead to
    int found = 1;                                 // the branches in the group that ends at lastBlock
    int branches = 1;
    unsigned base = block->number;
    // The farthest and the second farthest target, as distances from the first block.
    unsigned farthest = 0;
    unsigned second = 0;
    tagBLOCK *farthestBlock = 0;
    tagBLOCK *secondBlock = 0;
    for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut) {
        tagBLOCK *target = arc->destination;
        unsigned distance = target->number - base;
        if (distance > farthest) {
            if (farthest > second) {
                second = farthest;
                secondBlock = farthestBlock;
            }
            farthest = distance;
            farthestBlock = target;
        } else if (distance > second) {
            second = distance;
            secondBlock = target;
        }
        SbvSetBitInline(blocks, distance);
    }

    int visited = 0;
    for (tagBLOCK *b = block->next; b && visited < 0x7f; b = b->next) {
        ++visited;
        unsigned position = b->number - base;
        if (position > 0x80)
            return found > 1;
        int cost = BtCheckBlock(b);
        if (cost == -1)
            return found > 1;
        if (cost >= 2)
            ++branches;
        size += cost;
        for (tagARC *arc = b->outgoing; arc; arc = arc->nextOut) {
            tagBLOCK *target = arc->destination;
            unsigned distance = target->number - base;
            if (distance > farthest) {
                if (farthest > second) {
                    second = farthest;
                    secondBlock = farthestBlock;
                }
                farthest = distance;
                farthestBlock = target;
            } else if (distance > second && distance < farthest) {
                second = distance;
                secondBlock = target;
            }
            if (!SbvTestAndSetBit(blocks, distance))
                ++targets;
        }
        for (tagARC *arc = b->incoming; arc; arc = arc->nextIn)
            if (arc->source->number - base > position)
                return found > 1;
        if (--targets == 2) {
            found = branches;
            lastBlock = b;
            field_48 = (int)secondBlock;
            field_4c = (int)farthestBlock;
            field_20 = (unsigned short)size;
            field_28 = field_2c;
            field_30 = field_38;
            field_58 = field_54;
        }
    }
    int result = 1;
    if (found <= 1)
        result = 0;
    return result;
}

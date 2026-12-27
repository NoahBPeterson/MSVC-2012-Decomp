// Global data-flow: walk the blocks and update the available-expression sets.
#include "context.h"
struct tagSBV {
    char pad_0[0xc];
    tagSBV *next;                               // +0xc
};
struct tagBV {
    tagSBV *head;
    signed char pool;                           // +4
};
struct SbvFreePools {
    tagSBV *first[47];
    tagSBV *last[47];
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                // +4
    char pad_8[5];
    unsigned char flags;                        // +0xd, 1: an instruction
};

struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[0x18];
    Tuple *first;                               // +0x1c
    Tuple *end;                                 // +0x20
    char pad_24[0x20];
    tagBV *gen;                                 // +0x44
    tagBV *kill;                                // +0x48
    tagBV *field_4c;                            // +0x4c
};

void GdfUpdateGenKillForAvail(Tuple *t);
void GdfCalcAvail(tagBLOCK *first, tagBLOCK *last);

static __forceinline void SetCurrentSets(tagBV *gen, tagBV *kill, tagBV *field_4c)
{
    tlsContext.availableAtEnd = gen;
    tlsContext.tls_dd68 = kill;
    tlsContext.killedInBlock = field_4c;
}

// The bit vector library's own function, inlined here (src/bitvect/storage.cpp).
static __forceinline void SbvFreeList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if ((*(SbvFreePools *)tlsContext.firstFreeNode).first[pool])
            (*(SbvFreePools *)tlsContext.firstFreeNode).last[pool]->next = bv->head;
        else
            (*(SbvFreePools *)tlsContext.firstFreeNode).first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                (*(SbvFreePools *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

static __forceinline void GdfZeroGenKillForAvail()
{
    SbvFreeList(tlsContext.availableAtEnd);
    SbvFreeList(tlsContext.tls_dd68);
    SbvFreeList(tlsContext.killedInBlock);
}

static __forceinline void GdfCalcGenKillForAvail(tagBLOCK *block)
{
    SetCurrentSets(block->gen, block->kill, block->field_4c);
    GdfZeroGenKillForAvail();
    for (Tuple *t = block->first->next; t != block->end; t = t->next) {
        if (t->flags & 1)
            GdfUpdateGenKillForAvail(t);
    }
    SetCurrentSets(0, 0, 0);
}

// @ 0x10057fc0 forced 0,1,2,6,10,11,12,16,17,18,13,14,15,19,20,21,23,41,22~,24,25,7,8,31,32,34,40,33~,35,9,3,4,26,27,28,29,30,5,39,36,37,38; reg t545 edx; reg t541 edx; counts entry=1000 fill; speed off; frame align pad
void GdfAvailableExpressions(tagBLOCK *first, tagBLOCK *last)
{
    tagBLOCK *end = last->next;
    for (tagBLOCK *block = first; block != end; block = block->next)
        GdfCalcGenKillForAvail(block);
    GdfCalcAvail(first, last);
}

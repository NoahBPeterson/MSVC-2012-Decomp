// build: ltcg
// Stack slot coloring. Each candidate owns a vector, and a color has
// another pair. Return the sparse nodes before recycling the vectors.
#include "context.h"
struct tagSBV {
    unsigned firstBit, low, high;
    tagSBV *next;
};
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};
struct VectorPools {
    tagSBV *first[47], *last[47];
    tagBV *vectors[47];
};

char *getmem(unsigned, unsigned);

enum tagMEMPOOL { StackPool = 9 };
tagBV *BvAllocPbv(tagMEMPOOL);

struct tagFUNC;
struct tagSYM;
struct StackColor {
    tagBV *field_0, *field_4;
    int field_8[5];
};

class StackPack {
    void *locals;
    StackColor *colors;
    int elementCount;
    tagBV **interference;
    tagSYM *temps;
    unsigned char skipLiveness;
    char field_15[0xb];
    tagSYM **elements;
    int field_24;
    int colorCount;
    int tempCount;
protected:
    void Init(tagFUNC *);
    void CollectStackElements(tagFUNC *);
    void EnumerateStackElements();
    void ColoringStackLocals(tagFUNC *);
    void ColorStackElements(tagFUNC *, tagBV *);
    void StackPacking(tagFUNC *);
};

// The body from bitvect/storage.cpp lets the linked compiler see that
// SbvFreeList leaves its vector argument in ecx.
__declspec(noinline) void SbvFreeList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if ((*(VectorPools *)tlsContext.firstFreeNode).first[pool])
            (*(VectorPools *)tlsContext.firstFreeNode).last[pool]->next = bv->head;
        else
            (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

static __forceinline void FreeSet(tagBV *bv)
{
    if (bv) {
        SbvFreeList(bv);
        int pool = bv->pool;
        bv->nextFree = (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool];
        (*(VectorPools *)tlsContext.firstFreeNode).vectors[pool] = bv;
    }
}

// @ 0x10091a70 forced 0,1,2,22,3,4,5,6,7,9,10,11,12,13,14,15,16,17,18,19,20,21,8; conv ?ColorStackElements@StackPack@@IAEXPAUtagFUNC@@PAUtagBV@@@Z dead=2; prio s21 last; prio s23 last
void StackPack::StackPacking(tagFUNC *func)
{
    Init(func);
    CollectStackElements(func);
    if (elementCount)
        elements = (tagSYM **)getmem(8, elementCount * sizeof(tagSYM *));
    EnumerateStackElements();
    if (elementCount == tempCount)
        return;
    interference = (tagBV **)getmem(8, elementCount * sizeof(tagBV *));
    for (int i = 0; i < elementCount; ++i) {
        tagBV *bits = BvAllocPbv(StackPool);
        bits->pool = StackPool;
        interference[i] = bits;
    }
    if (!skipLiveness)
        ColoringStackLocals(func);
    // The linked call reserves this argument, which the callee does not read.
    ColorStackElements(func, 0);
    for (int i = 0; i < colorCount; ++i) {
        FreeSet(colors[i].field_4);
        FreeSet(colors[i].field_0);
    }
    for (int i = 0; i < elementCount; ++i)
        FreeSet(interference[i]);
    tlsContext.stacked = 1;
}

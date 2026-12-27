// build: ltcg
// Where a side of an instruction names several sets of symbols (PAS leaves), replaces them by one set that covers them all
// (interf.obj). Side 0 is what the instruction writes, side 1 what it reads.
#include "tuple.h"
#include "accessors.h"
#include "context.h"
CHECKED_READ(intrinNum)
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
enum tagMEMPOOL : int;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *head;
    int pool : 8;
    unsigned bitCount : 24;
};

struct VectorPools {
    tagSBV *first[47];
    tagSBV *last[47];
};

char *getmem(unsigned pool, unsigned bytes);

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFreeList(tagBV *);
void BvFreePbv(tagBV *);
unsigned ItfGenAggregatePasIndex(tagBV *, int, int *);

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = (*(VectorPools *)State()->firstFreeNode).first[pool];
    if (node) {
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *end = node + 9;
        tagSBV *item = node + 1;
        (*(VectorPools *)State()->firstFreeNode).first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        (*(VectorPools *)State()->firstFreeNode).last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned index)
{
    unsigned first = index & ~63u;
    tagSBV **link = &bv->head;
    tagSBV *node;
    for (node = *link; node; node = *link) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
    }
    node = AllocateNode(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void addIndex(tagBV *bv, unsigned index)
{
    GetOrAddNode(bv, index)->bits |= BIT_masks[index & 63];
}

// As in src/bitvect/storage.cpp, so that the link sees which registers it leaves alone.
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

// @ 0x100b7e50 forced 0,4,5,6,8,9,10,13,11,15,14,16,17,23,24,25,26,27,28,29,30,31,32,37,33,34,36,12,7,38,39,44,40,43,41,42,45,46,47,48,50,51,52,53,54,55,56,57,60,61,62,63,64,49,58,59,18,19,20,21,22,1,2,3,35; reg t695 esi; reg _next$1 ecx; prio _pas$1 last; reg _p$1#2 ecx; reg _p$1#3 ecx
void ItfMergeLeafPasIndices(Tuple *instr)
{
    tagBV *sets[2];
    unsigned previous[2], sums[2];
    int multiple[2], preserve[2];
    preserve[0] = 0;
    preserve[1] = 0;
    int sides = 2;
    if (instr->kind == 0x12 && (Read_intrinNum(instr) == 0x7a6 || Read_intrinNum(instr) == 0x7a7))
        sides = 1;

    for (int i = 0; i < sides; ++i) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)0);
        bv->pool = 0;
        sets[i] = bv;
        multiple[i] = 0;
        previous[i] = 0;
        sums[i] = 0;
        for (Tuple *p = i == 0 ? instr->dst : instr->src; p; p = p->next) {
            if (p->kind == KIND_PAS) {
                unsigned pas = p->field_24;
                addIndex(bv, pas);
                sums[i] += p->field_24;
                if (previous[i])
                    multiple[i] = 1;
                previous[i] = p->field_24;
            }
        }
    }
    if (multiple[0]) {
        for (Tuple *p = instr->dst; p; p = p->next)
            if (p->kind == KIND_PAS && (p->operandFlags & 0x100))
                preserve[0] = 1;
    }
    if (multiple[1]) {
        for (Tuple *p = instr->src; p; p = p->next)
            if (p->kind == KIND_PAS && (p->operandFlags & 0x100))
                preserve[1] = 1;
    }

    for (int i = 0; i < sides; ++i) {
        if (!multiple[i] || preserve[i])
            continue;
        for (Tuple *p = i == 0 ? instr->dst : instr->src; p;) {
            Tuple *next = p->next;
            if (p->kind == KIND_PAS) {
                (i == 0 ? Tuple::UnlinkDst : Tuple::UnlinkSrc)(instr, p);
                Tuple::Free(p);
            }
            p = next;
        }

        tagBV *bv = sets[i];
        int retained;
        unsigned aggregate = ItfGenAggregatePasIndex(bv, sums[i], &retained);
        if (!retained && bv) {
            SbvFreeList(bv);
            BvFreePbv(bv);
        }
        (i == 0 ? Tuple::AppendDstSymSet : Tuple::AppendSrcSymSet)(instr, aggregate);
    }
}

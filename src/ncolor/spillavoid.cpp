// Protect every physical register aliased by a live spill across its inclusive range.
// Sparse vector storage as in bitvect/storage.h.
#include "context.h"
typedef unsigned __int64 BitWord;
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

struct tagSYM {
    char pad_0[0x20];
    unsigned number;
};

struct SpillRange {
    tagSYM *reg;
    unsigned start, end;
};
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);

// The lazily initialised pointer to the physical-register overlap bit vectors.
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;

class AutoWriteLock {
public:
    rwlock *m_lock;                                 // 0x0
    bool locked;                                    // 0x4
    AutoWriteLock(rwlock *, char *, int);
};

class InitNColPhsyregOverlapsBvs {
public:
    static tagBV **create_new_value();
};

template<class T, rwlock *&Lock, class Init>
class SingletonPtr {
public:
    T volatile value;
    __forceinline operator T();
};
extern SingletonPtr<tagBV **, global_symtab_lock, InitNColPhsyregOverlapsBvs> NColPhysregOverlapsBvs;

template<class T, rwlock *&Lock, class Init>
SingletonPtr<T, Lock, Init>::operator T()
{
    if (!NColPhysregOverlapsBvs.value) {
        AutoWriteLock lock(Lock, 0, 0);
        if (!NColPhysregOverlapsBvs.value)
            NColPhysregOverlapsBvs.value = Init::create_new_value();
        if (lock.locked)
            lock.m_lock->Release();
    }
    return NColPhysregOverlapsBvs.value;
}

static __forceinline tagBV *newAvoidSet()
{
    tagBV *bv = (*(VectorPools *)tlsContext.firstFreeNode).vectors[8];
    if (bv) {
        (*(VectorPools *)tlsContext.firstFreeNode).vectors[8] = bv->nextFree;
        bv->head = 0;
    } else {
        bv = (tagBV *)getmem(8, sizeof(tagBV));
    }
    bv->pool = 8;
    return bv;
}

// Inlined SbvAlloc: a refill reserves ten nodes and returns the first.
static __forceinline tagSBV *allocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = (*(VectorPools *)tlsContext.firstFreeNode).first[pool];
    if (node) {
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        (*(VectorPools *)tlsContext.firstFreeNode).first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        (*(VectorPools *)tlsContext.firstFreeNode).last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
}

static __forceinline tagSBV *addNode(tagBV *bv, tagSBV *prev)
{
    tagSBV *node = allocateNode(bv);
    if (prev) {
        node->next = prev->next;
        prev->next = node;
    } else {
        node->next = bv->head;
        bv->head = node;
    }
    return node;
}

static __forceinline void copySet(tagBV *dst, tagBV *src)
{
    tagSBV *prev = 0;
    tagSBV *reuse = dst->head;
    for (tagSBV *s = src->head; s; s = s->next) {
        if (reuse) {
            prev = reuse;
            reuse = reuse->next;
        } else {
            prev = addNode(dst, prev);
        }
        prev->firstBit = s->firstBit;
        prev->bits = s->bits;
    }
    while (reuse) {
        tagSBV *next = reuse->next;
        SbvFreeNode(dst, reuse);
        reuse = next;
    }
}

static __forceinline void mergeSet(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        copySet(dst, src);
        return;
    }
    tagSBV **link = &dst->head;
    tagSBV *n = *link;
    tagSBV *s = src->head;
    while (n && s) {
        unsigned long bit = s->firstBit;
        if (n->firstBit >= bit) {
            if (n->firstBit > bit) {
                tagSBV *item = SbvAlloc(dst);
                item->firstBit = bit;
                item->next = n;
                *link = item;
                n = item;
            }
            n->bits |= s->bits;
            s = s->next;
        }
        link = &n->next;
        n = *link;
    }
    for (; s; s = s->next) {
        n = SbvAlloc(dst);
        n->firstBit = s->firstBit;
        n->bits = s->bits;
        *link = n;
        link = &n->next;
    }
}

// @ 0x10185380 forced 0,1,2,3,9,10,11,12,14,15,16,17,19,20,26,28,29,30,31~,33,45,46,47,48,27,34,35,36,37,39,40,41,42,43,44,21,22,23,24,25,13,38,18/4,5,6,7,8,32; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; frame align on; reg s#1 edi; slot tv653 -40; slot pool -44; slot link -44
void NColBuildSpillAvoid(unsigned count)
{
    for (unsigned i = 1; i <= count; ++i) {
        SpillRange *range = &tlsContext.tls_f644[i];
        unsigned end = range->end;
        if (!end)
            continue;
        tagBV *overlap = NColPhysregOverlapsBvs[range->reg->number];
        for (unsigned pos = range->start; pos <= end; ++pos) {
            if (!tlsContext.tls_f688[pos])
                tlsContext.tls_f688[pos] = newAvoidSet();
            mergeSet(tlsContext.tls_f688[pos], overlap);
        }
    }
}

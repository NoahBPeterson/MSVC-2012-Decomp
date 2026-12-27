// build: ltcg
// Begin available ranges for registers left after removing conflicts.
#include "tuple.h"
#include "accessors.h"
#include "context.h"
CHECKED_READ(next)
CHECKED_READ(reg)
CHECKED_READ(index)
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

struct tagSYM {
    char field_0[0x20];
    unsigned index;
};

typedef unsigned __int64 BitWord;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    int pool : 8;
    unsigned bitCount : 24;
};
extern const BitWord BIT_clear_masks[];
// SbvNextEx (src/bitvect/iterate.cpp) as the whole program's build sees it: it does not keep `pos`.
__declspec(noinline) unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    } else if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long base, word, bit;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = (unsigned long)(pos->remaining >> 32);
        base = 32;
    }
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + bit + base;
    pos->remaining &= BIT_clear_masks[index & 63];
    return index;
}
void SbvMinus(tagBV *, tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);

// The lazily initialised pointer to the physical-register overlap bit vectors.
class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoWriteLock {
public:
    rwlock *m_lock;
    bool locked;
    AutoWriteLock(rwlock *, char *, int);
};
__declspec(noinline) AutoWriteLock::AutoWriteLock(rwlock *lock, char *, int) : m_lock(lock), locked(true)
{
    lock->AcquireExclusive();
}
// Other callers pass other locks, so the constructor has to read its argument.
void LockOther(rwlock *other)
{
    AutoWriteLock lock(other, 0, 0);
    if (lock.locked)
        lock.m_lock->Release();
}
class InitNColPhsyregOverlapsBvs {
public:
    static tagBV **create_new_value();
};
template<class T, rwlock *&Lock, class Init>
class SingletonPtr {
public:
    T volatile value;
    operator T();
};
extern SingletonPtr<tagBV **, global_symtab_lock, InitNColPhsyregOverlapsBvs> NColPhysregOverlapsBvs;
// It names its only object instead of using `this`: the original's callers do not pass one.
template<class T, rwlock *&Lock, class Init>
__declspec(noinline) SingletonPtr<T, Lock, Init>::operator T()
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

static __forceinline tagBV **overlaps()
{
    if (!NColPhysregOverlapsBvs.value) {
        AutoWriteLock lock(global_symtab_lock, 0, 0);
        if (!NColPhysregOverlapsBvs.value)
            NColPhysregOverlapsBvs.value = InitNColPhsyregOverlapsBvs::create_new_value();
        if (lock.locked)
            lock.m_lock->Release();
    }
    return NColPhysregOverlapsBvs.value;
}

// The body of SbvMinus, inlined here.
static __forceinline void subtractOverlaps(tagBV *set, tagBV *mask)
{
    tagSBV *a = set->head, *b = mask->head;
    while (a && b) {
        if (a->firstBit < b->firstBit) {
            a = a->next;
        } else if (a->firstBit > b->firstBit) {
            b = b->next;
        } else {
            a->bits &= ~b->bits;
            b = b->next;
            if (!a->bits) {
                tagSBV *empty = a;
                a = a->next;
                SbvFreeNode(set, empty);
            } else {
                a = a->next;
            }
        }
    }
}

// SbvNextEx without a vector: the next set bit, or ~0.
static __forceinline unsigned long NextOf(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long word, base;
    if (low) {
        base = 0;
        word = low;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    unsigned long bit, next;
    if (_BitScanForward(&bit, word)) {
        bit += base;
        next = pos->node->firstBit + bit;
        pos->remaining &= BIT_clear_masks[next & 63];
    } else {
        next = ~0UL;
    }
    return next;
}

extern "C" void *__cdecl memset(void *, int, unsigned);

struct pool {
    pool *next;
    unsigned size;
};
class MEMALLO {
public:
    static pool *GetPool();
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};

// The original reads the thread state again where one plain access would be read once. Reached through a checked pointer
// (State) a field is a value of its own beside the direct read; which read uses which form was found by comparing the code.
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
// Where the first free range of a register is kept; the store reads the table again.
static __forceinline tagNCOLTUPRGN **Slot(unsigned long reg)
{
    tagNCOLTUPRGN **slot = &tlsContext.tls_f658[reg];
    __assume(slot != 0);
    return slot;
}

// A pool has an eight-byte header. Fresh space is cleared once, so a new
// range already has null links and zero endpoints when the caller takes it.
static __forceinline tagNCOLTUPRGN *newRange()
{
    const unsigned bytes = sizeof(tagNCOLTUPRGN);
    unsigned space = ((unsigned &)tlsContext.pools[0x2c]);
    if (space >= bytes) {
        char *p = ((char *&)tlsContext.pools[0x2b]);
        ((char *&)tlsContext.pools[0x2b]) += bytes;
        ((unsigned &)State()->pools[0x2c]) = space - bytes;
        return (tagNCOLTUPRGN *)p;
    }
    space = ((unsigned &)tlsContext.pools[0x2a]);
    if (space >= bytes) {
        char *p = ((char *&)tlsContext.pools[0x29]);
        ((char *&)tlsContext.pools[0x29]) += bytes;
        ((unsigned &)tlsContext.pools[0x2a]) = space - bytes;
        return (tagNCOLTUPRGN *)p;
    }
    pool *page = MEMALLO::GetPool();
    char *p = (char *)(page + 1);
    if (((unsigned &)State()->pools[0x2a]) > 4096 - sizeof(pool) - bytes) {
        page->next = ((pool *&)State()->pools[0x28])->next;
        ((pool *&)tlsContext.pools[0x28])->next = page;
        ((unsigned &)State()->pools[0x2c]) = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        ((char *&)State()->pools[0x2b]) = p + bytes;
    } else {
        page->next = ((pool *&)tlsContext.pools[0x28]);
        unsigned left = ((unsigned &)tlsContext.pools[0x2a]);
        ((char *&)tlsContext.pools[0x2b]) = ((char *&)tlsContext.pools[0x29]);
        ((pool *&)tlsContext.pools[0x28]) = page;
        ((unsigned &)tlsContext.pools[0x2c]) = left;
        ((char *&)tlsContext.pools[0x29]) = p;
        ((unsigned &)tlsContext.pools[0x2a]) = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        ((char *&)tlsContext.pools[0x29]) += bytes;
    }
    return (tagNCOLTUPRGN *)p;
}

// @ 0x10108870 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,33,29,30,31,32,36,37,38,34,35,39,41,40,42/43,44,45,46,47; lines docs/forced/10108870.txt
void NColStartAvailability(tagBV *available, tagBV *excluded, Tuple *t, unsigned end)
{
    tagSBVNEXTPOS skip;
    for (unsigned long i = SbvNextEx(excluded, &skip); i != ~0UL; i = SbvNextEx(0, &skip)) {
        tagBV **table = NColPhysregOverlapsBvs;
        SbvMinus(available, table[i]);
    }
    if (t) {
        for (Tuple *src = t->src; src; src = Read_next(src)) {
            if (src->kind != KIND_REG)
                continue;
            tagSYM *reg = Read_reg(src);
            if (reg) {
                subtractOverlaps(available, overlaps()[Read_index(reg)]);
            }
        }
    }
    tagSBVNEXTPOS free;
    for (unsigned long reg = SbvNextEx(available, &free); reg != ~0UL; reg = NextOf(&free)) {
        tagNCOLTUPRGN *range = newRange();
        range->end = end;
        range->next = tlsContext.tls_f658[reg];
        range->next->prev = range;
        *Slot(reg) = range;
    }
}

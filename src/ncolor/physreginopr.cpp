// build: ltcg
// Physical registers and overlapping subregisters in an operand list.
#include "tuple.h"

struct tagSYM {
    char pad_0[0xc];
    tagSYM *home;
    char pad_10[0x10];
    unsigned number;
    int size, offset;
    char pad_2c[0xc];
    unsigned candidate;
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    unsigned field_4;
    unsigned start, end;
};
struct tagNCOLREGION {
    tagNCOLREGION *next, *shorter, *middle, *longer;
    tagNCOLTUPRGN *ranges;
    char pad_14[8];
    tagSYM *physreg;
    char pad_20[0xc];
    unsigned start, end;
};
struct tagNCOLLIFETIME {
    char pad_0[0xc];
    tagNCOLREGION *tree;
    char pad_10[0x3c];
    unsigned flags;
    char pad_50[0xc];
};
struct ThreadState {
    char pad_0[0xf638];
    tagNCOLLIFETIME *lifetimes;
};
struct ThreadBlock {
    char pad_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;
// The original reads the thread state again where one plain access would be read once. Reached through a checked pointer
// (State) a field is a value of its own beside the direct read; which read uses which form was found by comparing the code.
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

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
struct tagBV;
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
// The pointer to the physical registers' overlap vectors is made at its first use; that code is written out below, where
// the original has it out of line.
extern SingletonPtr<tagBV **, global_symtab_lock, InitNColPhsyregOverlapsBvs> NColPhysregOverlapsBvs;

unsigned char SbvAnyCommon(tagBV *, tagBV *);
tagNCOLREGION *NColFindRegionInTree(tagNCOLREGION *, unsigned);
void NColRewriteAsTree(tagNCOLLIFETIME *);

static __forceinline tagNCOLTUPRGN *NColTupInRegion(tagNCOLREGION *r, unsigned pos)
{
    tagNCOLTUPRGN *range;
    for (range = r->ranges; range; range = range->next) {
        if (pos < range->start)
            return 0;
        if (pos <= range->end)
            return range;
    }
    return range;
}

// One level of the search in removeuse.cpp is inlined here.
static __forceinline tagNCOLREGION *findRegion(tagNCOLLIFETIME *life, unsigned pos)
{
    if (life->flags & 0x100) {
        NColRewriteAsTree(life);
        life->flags &= ~0x100;
    }
    tagNCOLREGION *r = life->tree;
    if (!r)
        return 0;
    if (pos < r->start)
        return NColFindRegionInTree(r->shorter, pos);
    if (pos > r->end)
        return NColFindRegionInTree(r->longer, pos);
    if (NColTupInRegion(r, pos))
        return r;
    return NColFindRegionInTree(r->middle, pos);
}

// @ 0x1006b7b0 forced 0,1,2,7,9,10,11,27,28,12,13,14,33,24,25,26,3,4,5,6,30,35,36,29~,15,19,20,21,16,17,18,8,32,23,22,31,34/37,38,39,40; speed off; frame align pad; counts entry=13759 fill @3=2234 @4=11525 L5#1=3788/11232 L7#1=7386/3846 L15#1=2473/8689 L15#2=6820/1869 L10#1=0/3777 L10#2=3776/1 L17#1=1926/1862 @1=982 @2=3495 L15#3=0/1869 L15#4=0/1869 L18#1=1862/0 L26#1=8/1854; copyprop L9#88 off
int NColPhysregInOprList(Tuple *cur, unsigned pos, tagSYM *sym)
{
    tagSYM *home = sym->home;
    for (; cur; cur = cur->next) {
        unsigned char kind = cur->kind;
        if (kind == KIND_REG) {
            tagSYM *reg = cur->reg;
            if (!reg) {
                tagNCOLLIFETIME *life = &State()->lifetimes[cur->sym->home->candidate];
                tagNCOLREGION *region = findRegion(life, pos);
                if (!region || !region->physreg)
                    continue;
                reg = region->physreg;
            }
            if (reg->home == home && (reg == sym ||
                (reg->offset < sym->size + sym->offset && sym->offset < reg->size + reg->offset)))
                return 1;
        } else if (cur->kind == 0xa) {
            if (!NColPhysregOverlapsBvs.value) {
                AutoWriteLock lock(global_symtab_lock, 0, 0);
                if (!NColPhysregOverlapsBvs.value)
                    NColPhysregOverlapsBvs.value = InitNColPhsyregOverlapsBvs::create_new_value();
                if (lock.locked)
                    lock.m_lock->Release();
            }
            tagBV **slot = &NColPhysregOverlapsBvs.value[sym->number];
            if (SbvAnyCommon((tagBV *)cur->sym, *slot))
                return 1;
        }
    }
    return 0;
}

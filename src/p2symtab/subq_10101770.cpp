// build: /EHs-c-
// symadd from p2symtab.obj: enters s in Symtab0 (module level, or through the LTCG table) or,
// when local != 0, in the current function's table. The 2005 compiler has the same function by
// name (MSVC-2005-Decomp/c2/p2symtab.c).
#include "symtab.h"
#include "context.h"

extern tagSYMTAB Symtab0;
class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **);

class rwlock {
    void *lock;
    int count;
    unsigned long owner;
public:
    __forceinline void AcquireExclusive()
    {
        unsigned long thread = GetCurrentThreadId();
        if (owner != thread) {
            AcquireSRWLockExclusive(&lock);
            owner = thread;
        }
        --count;
    }
    void Release();
};
extern rwlock *global_symtab_lock;

tagSYMBOL *ModPutSsr(tagSYMBOL *);
void SsrFixAaAddressed(tagSYMBOL *);
void SsrTryAddEntryPredefinedInfo(tagSYMBOL *);
void addsegment(tagSYMBOL *);

// Holds the symbol table's lock for the length of a scope, when asked to.
struct LockGuard {
    rwlock *lock;
    bool held;
    __forceinline LockGuard(rwlock *l, bool h) : lock(l), held(h) { if (held) lock->AcquireExclusive(); }
    __forceinline ~LockGuard() { if (held) lock->Release(); }
};

static __forceinline tagSYMTAB *LocalTable()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->funcSymtab;
}

// @ 0x10101770 forced 0,1,2,3,18,4,5,14,15,19,7,8,9,10,11,12,6,16,17,13; frame align on; speed off; counts entry=1000 fill
tagSYMBOL *__fastcall symadd(tagSYMBOL *s, int local)
{
    tagSYMBOL *orig = s;
    tagSYMTAB *table;
    int global = 0;
    if (local == 0) {
        global = 1;
        table = &Symtab0;
    } else
        table = LocalTable();
    LockGuard guard(global_symtab_lock, global != 0);
    unsigned bucket = s->hash & 0x3ff;
    if (global && Ltcg.value)
        s = ModPutSsr(s);
    else {
        s->next = table->buckets[bucket];
        table->buckets[bucket] = s;
    }
    SsrFixAaAddressed(s);
    if (s->field_34 == 4)
        SsrTryAddEntryPredefinedInfo(s);
    if (s->field_34 == 9 && orig == s)
        addsegment(s);
    return s;
}

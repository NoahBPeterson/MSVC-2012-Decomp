// build: ltcg /O2 /EHs-c-
// The symbol lookup by key in a given table. In the global table of a whole-program build a key is one of a module's
// own keys, which its map translates to a key of the whole program.
#include "symtab.h"
extern "C" long _InterlockedIncrement(volatile long *);
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);

class rwlock {
    void *lock;
    long count;             // the readers; negative while a writer holds the lock
    unsigned long owner;
public:
    __forceinline void AcquireShared()
    {
        unsigned long thread = GetCurrentThreadId();
        if (count < 0 && owner == thread)
            --count;
        else {
            AcquireSRWLockShared(&lock);
            _InterlockedIncrement(&count);
        }
    }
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
    // Release, at the two places where the original has it inlined; each has branch counts of its own.
    template<int Site> __forceinline void ReleaseInline()
    {
        if (count > 0) {
            _InterlockedDecrement(&count);
            ReleaseSRWLockShared(&lock);
        } else if (++count == 0) {
            owner = 0;
            ReleaseSRWLockExclusive(&lock);
        }
    }
};
extern rwlock *global_symtab_lock;
extern rwlock *SsrMapLock;
extern tagSYMTAB Symtab0;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
template<class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<unsigned long> L2Key;
extern int g_103e81b8;      // resolved entries keep the symbol
tagSYMBOL *symlook(unsigned long key, tagMOD *module);

extern tagSYMBOL *L2Symtab[];
// ModL2SymLook (mod.obj) with its body: the original keeps a value in edx over the call, as the link knows that the
// function leaves edx alone.
__declspec(noinline) tagSYMBOL *ModL2SymLook(unsigned long key)
{
    tagSYMBOL *symbol = L2Symtab[(key ^ (key >> 16)) & 0x3fff];
    while (symbol && symbol->hash != key)
        symbol = symbol->next;
    return symbol;
}

// An entry of a module's map from its own keys to the keys of the whole program. The top bit of the key says that
// the entry holds the symbol itself.
struct tagSSRMAP {
    tagSSRMAP *next;
    unsigned long key;
    union { unsigned long l2Key; tagSYMBOL *symbol; };

    __forceinline tagSYMBOL *GetL2Ssr()
    {
        rwlock *mapLock = SsrMapLock;
        mapLock->AcquireExclusive();
        tagSYMBOL *result;
        unsigned long saved = key;
        if (saved & 0x80000000) {
            result = symbol;
            mapLock->ReleaseInline<0>();
        } else {
            result = ModL2SymLook(l2Key);
            if (g_103e81b8) {
                symbol = result;
                key = saved | 0x80000000;
            }
            mapLock->Release();
        }
        return result;
    }
};
struct ModuleKeys {
    char field_0[0xc];
    tagSSRMAP **ssrMap;     // 0x0c
};
enum { SYMBOL_ALIAS = 0x21 };

static __forceinline tagSSRMAP *FindEntry(unsigned long key, tagMOD *module)
{
    if (!module)
        return 0;
    tagSSRMAP **map = ((ModuleKeys *)module)->ssrMap;
    tagSSRMAP *entry = map[key & 0x3ff];
    while (entry && (entry->key & 0x7fffffff) != key)
        entry = entry->next;
    return entry;
}

// @ 0x1011fba0 open 77% regalloc: the source is whole; with frame align on, branch counts for it and its helpers and about 20 register and priority lines only isGlobal is left: c2 keeps it in memory or in esi from its definition on, where the original loads it into esi at three joins; the stack slots follow from that
tagSYMBOL *symtablook(tagMOD *module, tagSYMTAB *table, unsigned long key)
{
    int isGlobal;
    bool locked;
    if (table == &Symtab0) {
        isGlobal = 1;
        locked = true;
    } else {
        isGlobal = 0;
        locked = false;
    }
    rwlock *lock = global_symtab_lock;
    if (locked)
        lock->AcquireShared();
    tagSYMBOL *result;
    if (Ltcg.value && isGlobal) {
        if (key < L2Key.value) {
            tagSSRMAP *entry = FindEntry(key, module);
            result = entry ? entry->GetL2Ssr() : 0;
        } else {
            result = ModL2SymLook(key);
        }
    } else {
        result = table->buckets[key & 0x3ff];
        while (result && result->hash != key)
            result = result->next;
        if (result && result->field_34 == SYMBOL_ALIAS) {
            result = symlook(result->aliasKey, module);
            if (locked)
                lock->Release();
            return result;
        }
    }
    if (result) {
        if (locked)
            lock->ReleaseInline<1>();
        return result;
    }
    if (locked)
        lock->Release();
    if (!isGlobal)
        result = symtablook(module, &Symtab0, key);
    return result;
}

// A caller with another table, or the link would take the table of the call above for a constant.
tagSYMBOL *symlooklocal(tagSYMTAB *table, unsigned long key, tagMOD *module)
{
    return symtablook(module, table, key);
}

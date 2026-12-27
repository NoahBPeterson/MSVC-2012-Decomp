// build: /O2 /EHs-c-
// The symbol lookup by key: the global table, then the table of the current function.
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
    // Release, at the two places where the original has it inlined. They run in different states (the first gives back
    // an exclusive lock, the second a shared one), so each has branch counts of its own.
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
struct tagL2SYMTAB { tagSYMBOL *buckets[0x4000]; };
extern tagL2SYMTAB L2Symtab;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
template<class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<unsigned long> L2Key;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e81b8;      // resolved entries keep the symbol
extern __declspec(thread) tagSYMBOL *tls_dd24;      // the current function's symbol
extern __declspec(thread) tagSYMTAB *tls_f704;      // the current function's table
tagSYMBOL *ModL2SymLook(unsigned long);
tagSYMBOL *symlooklocal(tagSYMTAB *table, unsigned long key, tagMOD *module);

// An entry of a module's map from its own keys to the keys of the whole program. The top bit of the key says that
// the entry holds the symbol itself.
struct tagSSRMAP {
    tagSSRMAP *next;
    unsigned long key;
    union { unsigned long l2Key; tagSYMBOL *symbol; };

    __forceinline unsigned long L2() { __assume(this != 0); return l2Key; }
    // ModL2SymLook of the key.
    __forceinline tagSYMBOL *LookL2()
    {
        for (tagSYMBOL *symbol = L2Symtab.buckets[(L2() ^ (L2() >> 16)) & 0x3fff]; symbol; symbol = symbol->next)
            if (symbol->hash == L2())
                return symbol;
        return 0;
    }
    __forceinline tagSYMBOL *GetL2Ssr()
    {
        rwlock *mapLock = SsrMapLock;
        mapLock->AcquireExclusive();
        tagSYMBOL *result;
        unsigned long saved = key;
        if (saved & 0x80000000) {
            result = symbol;
            mapLock->Release();
        } else {
            result = LookL2();
            if (g_103e81b8.value) {
                symbol = result;
                key = saved | 0x80000000;
            }
            mapLock->ReleaseInline<0>();
        }
        return result;
    }
};
struct ModuleKeys {
    char field_0[0xc];
    tagSSRMAP **ssrMap;     // 0x0c
};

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

static __forceinline tagSYMBOL *LookGlobal(unsigned long key, tagMOD *module)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireShared();
    tagSYMBOL *result;
    if (!Ltcg.value) {
        result = Symtab0.buckets[key & 0x3ff];
        while (result && result->hash != key)
            result = result->next;
    } else if (!key) {
        lock->Release();
        return 0;
    } else if (key < L2Key.value) {
        tagSSRMAP *entry = FindEntry(key, module);
        result = entry ? entry->GetL2Ssr() : 0;
    } else {
        result = ModL2SymLook(key);
    }
    lock->ReleaseInline<1>();
    return result;
}

// Looks the key up in the global table (LookGlobal is symlookglobal, inlined), then in the current function's.
// @ 0x10115f20 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,44,45,46,47,40,31,32,50,33,34,35,30,36,37,38,39,41,42,43,53,48,49/51,52; lines docs/forced/10115f20.txt
tagSYMBOL *symlook(unsigned long key, tagMOD *module)
{
    tagSYMBOL *result = LookGlobal(key, module);
    if (!result) {
        if (Ltcg.value) {
            if (!key)
                return 0;
            if (tls_dd24 && tls_dd24->module != module)
                return 0;
        }
        if (tls_f704)
            result = symlooklocal(tls_f704, key, module);
    }
    return result;
}

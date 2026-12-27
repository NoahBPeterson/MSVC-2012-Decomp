// build: ltcg /Ob1
#include "mod.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void *);

class rwlock {
    void *lock;
    int depth;
    unsigned long owner;
public:
    __forceinline void AcquireExclusive()
    {
        unsigned long thread = GetCurrentThreadId();
        if (owner != thread) {
            AcquireSRWLockExclusive(&lock);
            owner = thread;
        }
        --depth;
    }
    void Release();
};
extern rwlock *SsrMapLock;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e81b8;
struct tagSSRMAP {
    tagSSRMAP *next;
    unsigned long key;
    union { unsigned long l2Key; tagSYMBOL *symbol; };
    tagSYMBOL *GetL2Ssr(bool);
};

// The lookup leaves edx intact in the linked build.
struct tagL2SYMTAB { tagSYMBOL *buckets[0x4000]; };
extern tagL2SYMTAB L2Symtab;
tagSYMBOL *ModL2SymLook(unsigned long key)
{
    unsigned bucket = (key ^ (key >> 16)) & 0x3fff;
    for (tagSYMBOL *sym = L2Symtab.buckets[bucket]; sym; sym = sym->nextL2)
        if (sym->key == key)
            return sym;
    return 0;
}

// @ 0x1018e7b0 forced 0,1,2,4,5,6,7,3
tagSYMBOL *tagSSRMAP::GetL2Ssr(bool)
{
    rwlock *lock = SsrMapLock;
    lock->AcquireExclusive();
    unsigned long mask = 0x80000000;
    __assume(mask != 0);
    unsigned long saved = key;
    if (saved & mask) {
        tagSYMBOL *result = symbol;
        lock->Release();
        return result;
    }
    tagSYMBOL *found = ModL2SymLook(l2Key);
    if (g_103e81b8.value) {
        symbol = found;
        key = saved | mask;
    }
    tagSYMBOL *result = found;
    __assume(found == result);
    lock->Release();
    return result;
}

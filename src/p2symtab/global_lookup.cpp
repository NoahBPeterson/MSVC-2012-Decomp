#include "symtab.h"
extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
class rwlock {
    void *lock;
    long count;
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
    void Release();
};
extern rwlock *global_symtab_lock;
extern tagSYMTAB Symtab0;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
template<class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<unsigned long> L2Key;
struct tagSSRMAP { tagSYMBOL *GetL2Ssr(bool); };
tagSSRMAP *ModGetSsrMapFromL1Key(unsigned long, tagMOD *);
tagSYMBOL *ModL2SymLook(unsigned long);

// @ 0x1011fa60 forced 0,3,4,5,8,9,6,7,10,11,12,13,16,17,14,15/1,2; conv ?GetL2Ssr@tagSSRMAP@@QAEPAUtagSYMBOL@@_N@Z dead=1
tagSYMBOL *symlookglobal(unsigned long key, tagMOD *module)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireShared();
    tagSYMBOL *result;
    if (!Ltcg.value) {
        result = Symtab0.buckets[key & 1023];
        while (result && result->hash != key)
            result = result->next;
    } else if (!key) {
        result = 0;
    } else if (key < L2Key.value) {
        tagSSRMAP *entry = ModGetSsrMapFromL1Key(key, module);
        result = entry ? entry->GetL2Ssr(true) : 0;
    } else {
        result = ModL2SymLook(key);
    }
    lock->Release();
    return result;
}

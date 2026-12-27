// utccom.obj: CCOFF::XCOFFSymTabRO::GetCOFFSymRO - the read-only COM view of a COFF symbol.
#include <stdlib.h>
#include <string.h>
#include "utccom.h"

extern "C" long _InterlockedIncrement(volatile long *);
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedDecrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long *);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);
extern "C" const _GUID IID_IUnknown;

class rwlock {
public:
    void *lock;
    long count;
    unsigned long owner;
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
    __forceinline void Release()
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

struct tagCOFF_SYM;

template<int Pool, class T> class BTree {
    void *root;          // 0
    unsigned count;      // 4
    int field_8;         // 8
    unsigned height;     // c
    unsigned leafSize;   // 10
    unsigned nodeSize;   // 14
    unsigned leafBits;   // 18
    unsigned nodeBits;   // 1c
public:
    T *Find(unsigned index);
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;

template<int Pool, class T>
__forceinline T *BTree<Pool, T>::Find(unsigned index)
{
    struct Node {
        unsigned base;
        union { Node *children[1]; T *items[1]; };
    };
    rwlock *guard = global_symtab_lock;
    guard->AcquireShared();
    unsigned levels = height, shift = field_8;
    Node *node = (Node *)root;
    while (levels > 1) {
        node = node->children[(index - node->base) >> shift];
        shift -= --levels > 1 ? leafBits : nodeBits;
    }
    unsigned slot = index - node->base;
    guard->Release();
    return node->items[slot];
}

// This table is here because the compiler has the first entry's address folded into the search below.
// @ 0x10005df4 data
extern const tagINTERFACEENTRY _CCOFFSym_interfaceEntries[] = {
    { &__uuidof(ICOFFSymRO), offsetof(CCOFFSym, symbolRO) },
    { &__uuidof(ICOFFSymRW), offsetof(CCOFFSym, symbolRW) },
    { &__uuidof(IEnumAuxSym), offsetof(CCOFFSym, auxSyms) },
    { 0, ~0u }
};

__forceinline int CCOFFSym::ExternalQueryInterface(const _GUID *iid, void **out)
{
    const _GUID *id;
    for (unsigned i = 0; (id = _CCOFFSym_interfaceEntries[i].iid) != 0; ++i) {
        if (!memcmp(iid, id, sizeof(_GUID))) {
            *out = (char *)this + _CCOFFSym_interfaceEntries[i].offset;
            InterlockedIncrement(&references);
            return 1;
        }
    }
    if (!memcmp(iid, &IID_IUnknown, sizeof(_GUID))) {
        *out = &symbolRO;
        InterlockedIncrement(&references);
        return 1;
    }
    *out = 0;
    return 0;
}

// @ 0x1017c450 forced 0,3,4,5,6,8,9,10,11,12,15,16,18,19,21,23,24,29,30,31,32,17,7,20,22/1,2,13,14,25,26,27,28
long __stdcall CCOFF::XCOFFSymTabRO::GetCOFFSymRO(unsigned long index, ICOFFSymRO **out)
{
    tagCOFF_SYM *record = g_103e6fe4.value->Find(index);
    CCOFFSym *object = new (InPlace) CCOFFSym;
    if (!object)
        return 0x8007000e;
    object->record = record;
    object->index = index;
    object->field_8 = 1;
    object->ExternalQueryInterface(&__uuidof(ICOFFSymRO), (void **)out);
    return 0;
}

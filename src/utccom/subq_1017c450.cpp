// utccom.obj: CCOFF::XCOFFSymTabRO::GetCOFFSymRO - the read-only COM view of a COFF symbol.
#include <stdlib.h>
#include <string.h>

struct _GUID {
    unsigned long data1;
    unsigned short data2, data3;
    unsigned char data4[8];
};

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
extern "C" const _GUID _GUID_cbdfd0d1_b21f_11d1_a71b_0060083e8c78;  // ICOFFSymRO
extern "C" const _GUID _GUID_b966f266_47c9_42ee_bf73_e8b006231883;  // ICOFFSymRW
extern "C" const _GUID _GUID_083de150_b461_11d1_a71b_0060083e8c78;  // IEnumAuxSym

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
extern BTree<10, tagCOFF_SYM> *g_103e6fe4;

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

// The compiler keeps up to five freed objects of each kind for reuse.
struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

struct ICOFFSymRO;
struct tagINTERFACEENTRY {
    const _GUID *iid;
    unsigned offset;
};

struct CCOFFSym {
    tagCOFF_SYM *record;  // 0
    unsigned long index;  // 4
    int mode;             // 8
    long references;      // c
    struct XEnumAuxSym { virtual unsigned long __stdcall Release(); } auxSyms;    // 10
    struct XCOFFSymRO { virtual unsigned long __stdcall Release(); } symbolRO;    // 14
    struct XCOFFSymRW { virtual unsigned long __stdcall Release(); } symbolRW;    // 18
    static __forceinline void *operator new(unsigned size)
    {
        tagRECYCLEDATA &cache = RecycleData[2];
        if (cache.count > 0)
            return cache.objects[--cache.count];
        return malloc(size);
    }
    __forceinline CCOFFSym() { references = 0; mode = 0; }
    int ExternalQueryInterface(const _GUID *iid, void **out);
};

// Its definition is here because the compiler has the first entry's address folded into the search below.
extern const tagINTERFACEENTRY _CCOFFSym_interfaceEntries[] = {
    { &_GUID_cbdfd0d1_b21f_11d1_a71b_0060083e8c78, 0x14 },
    { &_GUID_b966f266_47c9_42ee_bf73_e8b006231883, 0x18 },
    { &_GUID_083de150_b461_11d1_a71b_0060083e8c78, 0x10 },
    { 0, 0xffffffff },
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

namespace CCOFF {
struct XCOFFSymTabRO {
    virtual long __stdcall GetCOFFSymRO(unsigned long index, ICOFFSymRO **out);
};
}

// @ 0x1017c450 forced 0,3,4,5,6,8,9,10,11,12,15,16,18,19,21,23,24,29,30,31,32,17,7,20,22/1,2,13,14,25,26,27,28
long __stdcall CCOFF::XCOFFSymTabRO::GetCOFFSymRO(unsigned long index, ICOFFSymRO **out)
{
    tagCOFF_SYM *record = g_103e6fe4->Find(index);
    CCOFFSym *object = new CCOFFSym;
    if (!object)
        return 0x8007000e;
    object->record = record;
    object->index = index;
    object->mode = 1;
    object->ExternalQueryInterface(&_GUID_cbdfd0d1_b21f_11d1_a71b_0060083e8c78, (void **)out);
    return 0;
}

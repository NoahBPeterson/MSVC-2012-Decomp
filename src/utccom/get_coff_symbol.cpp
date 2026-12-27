// Hands out one symbol of the object being made, by its index.
// build: ltcg /Ob1 /EHs-c- /GS
#include <excpt.h>
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
__declspec(dllimport) void *__cdecl malloc(unsigned);
}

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
struct AutoReadLock {
    rwlock *lock;
    bool locked;
    __forceinline AutoReadLock(rwlock *l) : lock(l), locked(true) { lock->AcquireShared(); }
    __forceinline ~AutoReadLock() { if (locked) lock->Release(); }
};

// As in coffemit.h, with the lookup open to the method below, which has it expanded in place.
template<int Pool, class T> class BTree {
    void *root;
    int field_4;
    unsigned field_8, height;
    int field_10, field_14;
    unsigned leafBits, nodeBits;
public:
    T **FindCore(unsigned);
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;      // the symbols of the object

template<int Pool, class T>
__forceinline T **BTree<Pool, T>::FindCore(unsigned index)
{
    struct Node {
        unsigned base;
        union { Node *children[1]; T *items[1]; };
    };
    unsigned levels = height, shift = field_8;
    Node *node = (Node *)root;
    while (levels > 1) {
        node = node->children[(index - node->base) >> shift];
        shift -= --levels > 1 ? leafBits : nodeBits;
    }
    return &node->items[index - node->base];
}

void *CCOFFSym::operator new(unsigned size) { return NewRecycled(RecycledCOFFSym, size); }

// The whole-program link must see the table of the interface, to leave its functions the stdcall convention.
template void EmitTables<CCOFF>(void *);

// @ 0x1011e590 forced 0,3,4,5,10,11,12,13,15,17,21,6,8,9,7,14/1,2,16,18,19,20
long __stdcall CCOFF::XCOFFSymTabRW::GetCOFFSymRW(unsigned long index, ICOFFSymRW **out)
{
    __try {
        BTree<10, tagCOFF_SYM> *symbols = g_103e6fe4.value;
        tagCOFF_SYM **slot;
        {
            AutoReadLock guard(global_symtab_lock);
            slot = symbols->FindCore(index);
        }
        tagCOFF_SYM *record = *slot;
        CCOFFSym *object = new CCOFFSym;
        if (!object)
            return 0x8007000e;
        object->record = record;
        object->index = index;
        object->field_8 = 2;
        object->ExternalQueryInterface(&__uuidof(ICOFFSymRW), (void **)out);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

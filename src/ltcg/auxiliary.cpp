#include "coffemit.h"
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
struct tagCOFF_SYM { int kind; };
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;
extern unsigned g_103fa9c8;
extern unsigned long g_103fa9cc;
struct ThreadState {
    char field_0[0x5918];
    int field_5918;
};
extern __declspec(thread) ThreadState tls_8;
void *CoffGetNextAuxSym(unsigned long *);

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

// @ 0x1011e250 forced 0,2,4,7,8,13,14,16,17,9,11,12,15,1,10/5,6,3
void *LtcgGetNextCOFFAuxSym(unsigned long index)
{
    if (!(g_103fa9c8 & 1)) {
        g_103fa9c8 |= 1;
        g_103fa9cc = 0;
    }
    if (index == ~0ul)
        return CoffGetNextAuxSym(&g_103fa9cc);
    ThreadState *state = &tls_8;
    __assume(state != 0); // Keep the TLS base calculation separate from the store.
    state->field_5918 = -1;
    if (g_103e6fe4.value->Find(index)->kind != 2)
        ++index;
    g_103fa9cc = index;
    return 0;
}

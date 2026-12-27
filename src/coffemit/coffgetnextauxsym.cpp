// Gives the next auxiliary symbol record; a section's record is made on the spot.
#include "coffemit.h"
#include "context.h"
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
union _IMAGE_AUX_SYMBOL_EX {
    struct {
        unsigned long length;
        unsigned short relocations, lines;
        unsigned long checksum;
        unsigned short number;
        unsigned char selection, reserved;
        short highNumber;
    } section;
    unsigned char bytes[20];
};
struct tagSYMBOL;
struct tagCOFF_SYM {
    int kind;
    long section;
    tagSYMBOL *symbol;
    _IMAGE_AUX_SYMBOL_EX *aux;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;
long CoffGetSectionAuxSym(_IMAGE_AUX_SYMBOL_EX *, tagCOFF_SYM *);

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
// @ 0x1011fea0 forced 0,2,5,6,7,8,10,11,12,13,15,17,18,19,16,14,9/1,3,4
void *CoffGetNextAuxSym(unsigned long *index)
{
    if (!index) {
        tlsContext.tls_5920 = ~0ul;
        return 0;
    }
    tagCOFF_SYM *sym = g_103e6fe4.value->Find(*index);
    switch (sym->kind) {
    case 2:
        if (tlsContext.tls_5920 == *index)
            return 0;
        tlsContext.tls_5920 = *index;
        (*(tagCOFF_SYM *)tlsContext.tls_5910).section = CoffGetSectionAuxSym(&(*(_IMAGE_AUX_SYMBOL_EX *)tlsContext.tls_58fc), sym);
        (*(_IMAGE_AUX_SYMBOL_EX *)tlsContext.tls_58fc).section.lines = 0xffff;
        (*(tagCOFF_SYM *)tlsContext.tls_5910).kind = 5;
        (*(tagCOFF_SYM *)tlsContext.tls_5910).aux = &(*(_IMAGE_AUX_SYMBOL_EX *)tlsContext.tls_58fc);
        return &(*(tagCOFF_SYM *)tlsContext.tls_5910);
    default:
        ++*index;
        return sym;
    }
}

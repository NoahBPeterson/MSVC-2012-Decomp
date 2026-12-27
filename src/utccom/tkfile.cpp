// build: ltcg /Ob1 /EHs-c- /GS
#include <excpt.h>
#include <stddef.h>
#include <stdlib.h>
#include "coffobject.h"
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};

// As in link_factories.cpp, the linked allocator ignores the size argument.
void *CLinkData::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[6];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(CLinkData));
}

// The whole-program link must see the table of the interface, to leave TkFile the stdcall convention.
template void EmitTables<CObjectContrib>(void *);

class rwlock {
public:
    void AcquireShared();
    void Release();
};
extern rwlock *global_symtab_lock;
struct AutoReadLock {
    rwlock *lock;
    bool locked;
    ~AutoReadLock() { if (locked) lock->Release(); }
};

struct tagCOFF_SYM;
template<int Pool, class T> class BTree {
    friend struct CObjectContrib::XObjectContrib;
    T **FindCore(unsigned);
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;
unsigned __int64 CoffGetSymToken(void *);

// @ 0x1011af90 forced 0,2,6,1/3,4,5
long __stdcall CObjectContrib::XObjectContrib::TkFile(unsigned __int64 *out)
{
    CObjectContrib *self = OWNER(CObjectContrib, contribution);
    __try {
        unsigned index = self->section->symbolIndex;
        BTree<10, tagCOFF_SYM> *tree = g_103e6fe4.value;
        tagCOFF_SYM **slot;
        {
            AutoReadLock guard = { global_symtab_lock, true };
            guard.lock->AcquireShared();
            slot = tree->FindCore(index);
        }
        *out = CoffGetSymToken(*slot);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

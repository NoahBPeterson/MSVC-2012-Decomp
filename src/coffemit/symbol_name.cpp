#include <string.h>
#pragma intrinsic(strlen)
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
struct tagSTRINGTABLEITEM {
    char *text;
    unsigned short size;
};
template<int Pool, class T> class BTree {
    T **FindCore(unsigned);
public:
    __forceinline T *FindLocked(unsigned index)
    {
        rwlock *lock = global_symtab_lock;
        lock->AcquireShared();
        T **slot = FindCore(index);
        lock->Release();
        return *slot;
    }
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagSTRINGTABLEITEM> *, ValidateNoWorkerWrite> g_103e6fcc;
struct CoffSymbol {
    union {
        char text[8];
        struct { unsigned zero, index; } longName;
    };
    unsigned value;
};
struct SectionName { int field_0; char *name; };
struct SectionRef { int field_0; SectionName *section; };
struct SymbolRef {
    int kind;
    char field_4[8];
    union { CoffSymbol *record; SectionRef *ref; };
};

// @ 0x100f5cd0 forced 0,1,2,3,6,7,20,8,9,10,11,12,14,13,19,4,5,18/15,16,17; speed off
int CoffGetSymName(void *handle, char **out)
{
    SymbolRef *sym = (SymbolRef *)handle;
    switch (sym->kind) {
    case 1:
        *out = ".file";
        return 5;
    case 2:
        *out = sym->ref->section->name;
        return strlen(*out);
    }
    CoffSymbol *record = sym->record;
    if (!record->longName.zero) {
        tagSTRINGTABLEITEM *item = g_103e6fcc.value->FindLocked(record->longName.index);
        *out = item->text;
        return item->size;
    }
    // The scan tests the byte following a full eight-byte name before the bound.
    char *name = (char *)record;
    *out = name;
    int n = 0;
    while (name[n] && n < 8)
        ++n;
    return n == 8 ? -9 : n + 1;
}

// build: /EHs-c-
#include "real_constant.h"

struct tagSYMBOL;
char *getmem(unsigned, unsigned);
class rwlock {
public:
    void AcquireShared();
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;

class AutoWriteLock {
    rwlock *lock;
    bool locked;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (locked) lock->Release(); }
};

struct FloatEntry {
    FloatEntry *next;
    s_realt value;
    int size;
    tagSYMBOL *symbol;
    long offset;
};
union tagXMMVALTYPE { unsigned __int64 lanes[2]; };
union tagYMMVALTYPE { unsigned __int64 lanes[4]; };
template<class T> struct VectorEntry {
    VectorEntry *next;
    T value;
    tagSYMBOL *symbol;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<FloatEntry *, ValidateNoWorkerWrite> g_103e8008;
extern VectorEntry<tagXMMVALTYPE> *g_103e800c;
extern VectorEntry<tagYMMVALTYPE> *g_103e8014;

// @ 0x100f40b0 forced frame align pad; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
void MscAddFloatConstSsr(s_realt *value, tagSYMBOL *symbol, int size, long)
{
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    FloatEntry *entry = (FloatEntry *)getmem(5, sizeof(FloatEntry));
    entry->next = g_103e8008.value;
    g_103e8008.value = entry;
    entry->value = *value;
    entry->offset = 0;
    FloatEntry *__restrict tail = entry; // guard does not alias the allocated entry
    tail->size = size;
    tail->symbol = symbol;
}

// @ 0x10119620 forced 0,1,2,6,7,3,4,5
s_realt *MscFindFloatValue(tagSYMBOL *symbol, int size, long offset)
{
    rwlock *lock = global_symtab_lock;
    s_realt *result = 0;
    lock->AcquireShared();
    for (FloatEntry *entry = g_103e8008.value; entry; entry = entry->next)
        if (symbol == entry->symbol && entry->offset == offset && entry->size == size)
            result = &entry->value;
    lock->Release();
    return result;
}

template<class T>
static __forceinline void addVector(VectorEntry<T> *&head, unsigned char *data, tagSYMBOL *symbol)
{
    VectorEntry<T> *entry = (VectorEntry<T> *)getmem(5, sizeof(VectorEntry<T>));
    entry->next = head;
    entry->symbol = symbol;
    entry->value = *(const T *)data;
    head = entry;
}

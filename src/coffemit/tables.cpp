// Section, symbol and string indices used by the COFF emitter.
#include "coffemit.h"

class rwlock {
public:
    void AcquireShared();
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;

class AutoReadLock {
    rwlock *lock;
    bool locked;
public:
    AutoReadLock(rwlock *, char *, int);
};

class AutoWriteLock {
    rwlock *lock;
    bool locked;
public:
    AutoWriteLock(rwlock *, char *, int);
};

// @ 0x100f5240 exact
AutoReadLock::AutoReadLock(rwlock *l, char *, int) : lock(l), locked(true)
{
    lock->AcquireShared();
}

// @ 0x100f5260 exact
AutoWriteLock::AutoWriteLock(rwlock *l, char *, int) : lock(l), locked(true)
{
    lock->AcquireExclusive();
}

template<int Pool, class T>
unsigned BTree<Pool, T>::Append(T *item)
{
    unsigned index = count++;
    Add(index, item);
    return index;
}

template<int Pool, class T>
T *BTree<Pool, T>::Find(unsigned index)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireShared();
    T **slot = FindCore(index);
    lock->Release();
    return *slot;
}

struct tagCOFF_SYM;

// @ 0x100f4c00 exact
template unsigned BTree<10, tagCOFF_SYM>::Append(tagCOFF_SYM *);
// @ 0x101a3760 exact
template unsigned BTree<10, tagCOFF_VIRTSECT>::Append(tagCOFF_VIRTSECT *);
// @ 0x101197a0 exact
template tagCOFF_PHYSSECT *BTree<10, tagCOFF_PHYSSECT>::Find(unsigned);
// @ 0x1011af60 exact
template tagCOFF_VIRTSECT *BTree<10, tagCOFF_VIRTSECT>::Find(unsigned);

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_PHYSSECT> *, ValidateNoWorkerWrite> g_103e6fe0;

// @ 0x100f7390 forced counts entry=160 fill
void *CoffGetNextSection(int restart)
{
    return g_103e6fe0.value->Foreach(bool(restart));
}

// @ 0x101aefe0 exact
void CoffUpdateSectionAlignment(long section, unsigned long alignment)
{
    g_103e6fdc->Find(section)->flags |= alignment;
}

struct tagSTRINGTABLEITEM {
    char *text;
    unsigned short size;
    unsigned char emitted : 1;
};
tagSTRINGTABLEITEM *CoffAllocSTI(unsigned long *index);
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagSTRINGTABLEITEM> *, ValidateNoWorkerWrite> g_103e6fcc;
// A struct because of the code: the compiler gives a one-member struct its register before any plain int, and
// CoffEmitString has this offset in ecx, before the size. Perhaps an AccessControlled<unsigned long, ...> like other
// globals (a guess).
struct StringTableOffset { unsigned long value; };
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> g_103e6fd0; // next string table offset

// @ 0x100f7240 exact
unsigned long CoffAddString(char *text, int length)
{
    unsigned long index;
    tagSTRINGTABLEITEM *item = CoffAllocSTI(&index);
    item->text = text;
    item->size = (unsigned short)(length + 1);
    return index;
}

// @ 0x100f7210 exact
unsigned long CoffEmitString(int index)
{
    tagSTRINGTABLEITEM *item = g_103e6fcc.value->Find(index);
    item->emitted = 1;
    unsigned long offset = g_103e6fd0.value;
    g_103e6fd0.value += item->size;
    return offset;
}

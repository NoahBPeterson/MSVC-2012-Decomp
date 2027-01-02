// build: ltcg /Ob1 /EHs-c-
#include "rwlock.h"
#include "coffemit.h"

extern rwlock *global_symtab_lock;

class AutoReadLock {
    rwlock *lock;
    bool locked;
public:
    AutoReadLock(rwlock *, char *, int);
    ~AutoReadLock() { if (locked) lock->Release(); }
};

// Keep the constructor visible so LTCG can discard the source location.
AutoReadLock::AutoReadLock(rwlock *l, char *, int) : lock(l), locked(true)
{
    lock->AcquireShared();
}

struct tagCOFF_SYM;
struct tagSTRINGTABLEITEM;
template<int Pool, class T>
T *BTree<Pool, T>::Find(unsigned index)
{
    T **slot;
    {
        // The lock itself is loaded at the call site, unlike the two unused arguments.
        AutoReadLock guard((rwlock *volatile &)global_symtab_lock, 0, 0);
        slot = FindCore(index);
    }
    return *slot;
}

// @ 0x100f4ec0 forced frame align pad
template tagCOFF_SYM *BTree<10, tagCOFF_SYM>::Find(unsigned);
// @ 0x100f71d0 exact
template tagSTRINGTABLEITEM *BTree<10, tagSTRINGTABLEITEM>::Find(unsigned);

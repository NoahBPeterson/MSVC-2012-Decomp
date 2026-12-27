// build: /EHs-c-
#include "symtab.h"

class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e821c;
extern __declspec(thread) tagSYMLIST *tls_3b8;
tagSYMLIST *SsrRemoveFromSymList(tagSYMBOL *, tagSYMLIST **);
tagSYMBOL *SsrFindInitializerSeg(tagSYMBOL *);
char *getmem(unsigned, unsigned);

// @ 0x100f3370 forced 0,1,2,3,5,4; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
int SsrRemoveFromGAllocSymList(tagSYMBOL *sym, tagSYMLIST **list)
{
    tagSYMLIST *removed;
    {
        AutoWriteLock guard(global_symtab_lock, 0, 0);
        removed = SsrRemoveFromSymList(sym, list);
    }
    if (!removed)
        return 0;
    // Both accesses use the same computed address in the thread's block.
    tagSYMLIST **freeList = &tls_3b8;
    removed->next = *freeList;
    *freeList = removed;
    return 1;
}

// @ 0x100f4ab0 forced 0,2,3,4,1; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
tagSYMBOL *SsrAddInitializerSeg(tagSYMBOL *sym)
{
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    tagSYMBOL *found = SsrFindInitializerSeg(sym);
    if (!found) {
        tagSYMLIST *item = (tagSYMLIST *)getmem(31, sizeof(tagSYMLIST));
        item->symbol = sym;
        item->next = g_103e821c.value;
        g_103e821c.value = item;
        found = sym;
    }
    return found;
}

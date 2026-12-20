// build: ltcg /Ob1 /EHs-c-
#include "symtab.h"
extern "C" int __cdecl strcmp(const char *, const char *);
#pragma intrinsic(strcmp)

class rwlock {
public:
    void AcquireShared();
    void Release();
};
// Keep the lock load at each call site rather than specializing the constructor.
extern rwlock *global_symtab_lock;
class AutoReadLock {
    rwlock *lock;
    bool locked;
public:
    AutoReadLock(rwlock *, char *, int);
    ~AutoReadLock() { if (locked) lock->Release(); }
};

// Keep the constructor visible for LTCG to drop its diagnostic arguments.
AutoReadLock::AutoReadLock(rwlock *l, char *, int) : lock(l), locked(true)
{
    lock->AcquireShared();
}

struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;
};
extern tagSYMLIST *g_103e821c;

// @ 0x100f4b10 open 94% frame: original reserves sub esp,0xc and pushes ebx in the prologue with one shared exit; ours uses push ecx x2 and pushes ebx inside the loop
tagSYMBOL *SsrFindInitializerSeg(tagSYMBOL *sym)
{
    tagSYMBOL *found = 0;
    rwlock *volatile &lock = global_symtab_lock;
    AutoReadLock guard(lock, 0, 0);
    for (tagSYMLIST *item = g_103e821c; item; item = item->next) {
        char *name = item->symbol->name;
        if (name == sym->name || !strcmp(name, sym->name)) {
            found = item->symbol;
            break;
        }
    }
    return found;
}

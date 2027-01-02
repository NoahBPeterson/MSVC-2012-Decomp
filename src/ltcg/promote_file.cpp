#include "rwlock.h"
#include "access.h"
extern rwlock *global_symtab_lock;
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int) throw();
    ~AutoWriteLock() throw() { if (held) lock->Release(); }
};
struct tagFILEMAPLIST {
    tagFILEMAPLIST *next, *prev;
};
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapList, FileMapListEnd;

// @ 0x101d1ab0 forced shrinkwrap off; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
void LtcgPromoteFile(tagFILEMAPLIST *map)
{
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    if (map->prev) {
        map->prev->next = map->next;
        if (map->next)
            map->next->prev = map->prev;
        else {
            FileMapListEnd.value = FileMapListEnd.value->prev;
            FileMapListEnd.value->next = 0;
        }
        map->next = FileMapList.value;
        map->prev = 0;
        FileMapList.value->prev = map;
        FileMapList.value = map;
    }
}

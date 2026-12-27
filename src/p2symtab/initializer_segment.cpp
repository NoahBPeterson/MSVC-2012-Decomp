// build: ltcg /Ob1 /EHs-c- /Oi
#include <string.h>
class rwlock {
public:
    void AcquireShared();
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoReadLock {
    rwlock *lock;
    bool locked;
public:
    AutoReadLock(rwlock *, char *, int);
    ~AutoReadLock() { if (locked) lock->Release(); }
};
// LTCG drops the constructor's source location.
AutoReadLock::AutoReadLock(rwlock *l, char *, int) : lock(l), locked(true)
{
    lock->AcquireShared();
}
struct tagSYMBOL {
    unsigned field_0;
    char *name;
};
struct SegmentEntry {
    SegmentEntry *next;
    tagSYMBOL *segment;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct tagSYMLIST;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e821c;

// @ 0x100f4b10 forced 0,1,2,13,14,15,16,3,4,5,6,7,8,10,11,12,9; frame align pad
tagSYMBOL *SsrFindInitializerSeg(tagSYMBOL *sym)
{
    tagSYMBOL *result = 0;
    AutoReadLock guard((rwlock *volatile &)global_symtab_lock, 0, 0);
    for (SegmentEntry *entry = ((SegmentEntry *)g_103e821c.value); entry; entry = entry->next) {
        char *name = entry->segment->name;
        if (name == sym->name || !strcmp(name, sym->name)) {
            result = entry->segment;
            break;
        }
    }
    return result;
}

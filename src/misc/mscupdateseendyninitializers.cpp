// build: ltcg /Ob1
// Adds a function that is a dynamic initialiser to the list of those seen.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagFUNC { tagSYMBOL *sym; };
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
class rwlock { public: void Release() throw(); void AcquireExclusive() throw(); };
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    __declspec(noinline) AutoWriteLock(rwlock *lock, char *file, int line) throw() : lock(lock), held(true) { lock->AcquireExclusive(); }
    ~AutoWriteLock() { if (held) lock->Release(); }
};

extern rwlock *global_symtab_lock;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> g_103e8164;
int is_entrypoint_helper(tagSYMBOL *, int) throw();
template <class N> N *MscListNew(int pool, N **freeList) throw();
static __forceinline void Push(tagSYMLIST *entry, tagSYMBOL *sym, tagSYMLIST *&head)
{
    entry->sym = sym;
    entry->next = head;
    head = entry;
}
// @ 0x1004dad0 forced 0,5/1,2,3,4
void MscUpdateSeenDynInitializers(tagFUNC *func)
{
    tagSYMBOL *sym = func->sym;
    if (!Ltcg.value && (sym->bits & 0x1e0) != 0x60 && !is_entrypoint_helper(sym, 1)) {
        AutoWriteLock lock(global_symtab_lock, 0, 0);
        tagSYMLIST *entry = MscListNew<tagSYMLIST>(5, &tlsContext.freeSymLists);
        Push(entry, sym, g_103e8164.value);
    }
}
// Stands in for the other callers, which pass other locks.
__declspec(noinline) void LockOther(rwlock *other)
{
    AutoWriteLock lock(other, 0, 0);
}

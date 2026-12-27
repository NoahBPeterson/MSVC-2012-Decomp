// build: ltcg /Ob1
// Adds a function that is a dynamic initialiser to the list of those seen.
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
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
struct SymbolThreadState {
    char field_0[0x3b8];
    tagSYMLIST *freeList;           // 0x3b8
};
__declspec(thread) SymbolThreadState tls_0;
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
        tagSYMLIST *entry = MscListNew<tagSYMLIST>(5, &tls_0.freeList);
        Push(entry, sym, g_103e8164.value);
    }
}
// Stands in for the other callers, which pass other locks.
__declspec(noinline) void LockOther(rwlock *other)
{
    AutoWriteLock lock(other, 0, 0);
}

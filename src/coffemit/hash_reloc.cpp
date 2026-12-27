extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **);
class rwlock {
    void *lock;
    int count;
    unsigned long owner;
public:
    __forceinline void AcquireExclusive()
    {
        unsigned long thread = GetCurrentThreadId();
        if (owner != thread) {
            AcquireSRWLockExclusive(&lock);
            owner = thread;
        }
        --count;
    }
    void Release();
};
extern rwlock *global_symtab_lock;
struct _IMAGE_RELOCATION;
struct RelocNode {
    unsigned key;
    _IMAGE_RELOCATION *record;
    RelocNode *next;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x28];
    unsigned key;
    char field_2c[8];
    unsigned char kind;
    char field_35[6];
    unsigned flags;
    char field_3f[15];
    RelocNode *relocs;
    char field_52[0x54];
    RelocNode *extraRelocs;
};
#pragma pack(pop)
extern RelocNode *g_103e5fa0[1024];
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<void *(__fastcall *)(unsigned), ValidateNoWorkerWrite> g_103e6fb4;

// @ 0x1011fb00 forced 0,1,2,3,4,8,5,7,6
void HashRelocInsert(tagSYMBOL *sym, _IMAGE_RELOCATION *record)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    unsigned key = sym->key;
    RelocNode *node = (RelocNode *)g_103e6fb4.value(sizeof(RelocNode));
    node->key = key;
    node->record = record;
    if (sym->kind == 4 && (sym->flags & 0x8000)) {
        node->next = sym->extraRelocs;
        sym->extraRelocs = node;
    } else if (sym->kind == 3) {
        node->next = sym->relocs;
        sym->relocs = node;
    } else {
        unsigned bucket = key & 1023;
        node->next = g_103e5fa0[bucket];
        g_103e5fa0[bucket] = node;
    }
    lock->Release();
}

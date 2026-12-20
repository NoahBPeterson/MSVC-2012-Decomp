// build: /Zc:wchar_t-
// Chains a relocation onto the symbol's list (or the global hash) under the symbol-table write lock.
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **lock);

class rwlock {
    void *lock;
    int count;
    unsigned long owner;
public:
    void Release();
    __forceinline void AcquireExclusive()
    {
        unsigned long thread = GetCurrentThreadId();
        if (owner != thread) {
            AcquireSRWLockExclusive(&lock);
            owner = thread;
        }
        count--;
    }
};
extern rwlock *global_symtab_lock;

struct _IMAGE_RELOCATION;

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x28];
    unsigned long field_28;
    char pad_2c[0x34 - 0x2c];
    unsigned char kind;         // 0x34
    char pad_35[0x3b - 0x35];
    unsigned flags;             // 0x3b
    char pad_3f[0x4e - 0x3f];
    struct RelocNode *list_4e;  // 0x4e
    char pad_52[0xa6 - 0x52];
    struct RelocNode *list_a6;  // 0xa6
};
#pragma pack(pop)

struct RelocNode {
    unsigned long key;
    _IMAGE_RELOCATION *reloc;
    RelocNode *next;
};

extern RelocNode *(__fastcall *g_103e6fb4)(unsigned);
extern RelocNode *g_103e5fa0[0x400];

// @ 0x1011fb00 layout
void __fastcall HashRelocInsert(tagSYMBOL *sym, _IMAGE_RELOCATION *reloc)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    unsigned long key = sym->field_28;
    RelocNode *n = g_103e6fb4(sizeof(RelocNode));
    n->key = key;
    n->reloc = reloc;
    if (sym->kind == 4 && (sym->flags & 0x8000)) {
        n->next = sym->list_a6;
        sym->list_a6 = n;
    } else if (sym->kind == 3) {
        n->next = sym->list_4e;
        sym->list_4e = n;
    } else {
        unsigned i = key & 0x3ff;
        n->next = g_103e5fa0[i];
        g_103e5fa0[i] = n;
    }
    lock->Release();
}

#include "fesymbol.h"
#include "access.h"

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
struct tagRELOC_HASH {
    unsigned key;
    _IMAGE_RELOCATION *record;
    tagRELOC_HASH *next;
};
#pragma pack(push, 1)
#pragma pack(pop)
extern LockedAccess<tagRELOC_HASH *, global_symtab_lock> g_103e5fa0[1024];    // the relocations, by the key of their symbol
extern AccessControlled<void *(__fastcall *)(unsigned), ValidateNoWorkerWrite> g_103e6fb4;

// @ 0x1011fb00 forced 0,1,2,3,4,8,5,7,6
void HashRelocInsert(tagSYMBOL *sym, _IMAGE_RELOCATION *record)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    unsigned key = sym->key;
    tagRELOC_HASH *node = (tagRELOC_HASH *)g_103e6fb4.value(sizeof(tagRELOC_HASH));
    node->key = key;
    node->record = record;
    if (sym->kind == 4 && (sym->flags_3b & 0x8000)) {
        node->next = sym->extraRelocs;
        sym->extraRelocs = node;
    } else if (sym->kind == 3) {
        node->next = sym->relocs;
        sym->relocs = node;
    } else {
        unsigned bucket = key & 1023;
        node->next = g_103e5fa0[bucket].value;
        g_103e5fa0[bucket].value = node;
    }
    lock->Release();
}

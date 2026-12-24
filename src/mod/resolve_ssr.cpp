// build: ltcg /Ob1
#include "mod.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void *);

class rwlock {
    void *lock;
    int depth;
    unsigned long owner;
public:
    __forceinline void AcquireExclusive()
    {
        unsigned long thread = GetCurrentThreadId();
        if (owner != thread) {
            AcquireSRWLockExclusive(&lock);
            owner = thread;
        }
        --depth;
    }
    void Release();
};
extern rwlock *SsrMapLock;
extern int g_103e81b8;
struct tagSSRMAP {
    tagSSRMAP *next;
    unsigned long key;
    union { unsigned long l2Key; tagSYMBOL *symbol; };
    tagSYMBOL *GetL2Ssr(bool);
};

// The lookup leaves edx intact in the linked build.
struct tagL2SYMTAB { tagSYMBOL *buckets[0x4000]; };
extern tagL2SYMTAB L2Symtab;
tagSYMBOL *ModL2SymLook(unsigned long key)
{
    unsigned bucket = (key ^ (key >> 16)) & 0x3fff;
    for (tagSYMBOL *sym = L2Symtab.buckets[bucket]; sym; sym = sym->nextL2)
        if (sym->key == key)
            return sym;
    return 0;
}

// @ 0x1018e7b0 open 82% regalloc: the original keeps the mask 0x80000000 in ebx over the lookup; with the mask in a local and two copyprop sites off (the test's, the or's) that comes out, and the registers with it, but the lookup result is then spilled over the or instead of copied from eax to edi after it; no spelling kept it apart from the return value
tagSYMBOL *tagSSRMAP::GetL2Ssr(bool)
{
    rwlock *lock = SsrMapLock;
    lock->AcquireExclusive();
    tagSYMBOL *result;
    unsigned long saved = key;
    if (saved & 0x80000000)
        result = symbol;
    else {
        result = ModL2SymLook(l2Key);
        if (g_103e81b8) {
            symbol = result;
            key = saved | 0x80000000;
        }
    }
    lock->Release();
    return result;
}

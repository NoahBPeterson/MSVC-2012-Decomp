// build: /EHs-c-
#include <new>
#include "context.h"
char *getmem(unsigned, unsigned);
class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;
template<class T> T *HeapAllocate();
struct tagMOD;
class IdScopeManager {
    char field_0[0x58];
public:
    IdScopeManager(tagMOD *);
};
namespace DebugInfoClasses {
class ModFileHash {
public:
    unsigned long AddSourceFile(const char *, unsigned char, unsigned char, unsigned char *);
};
}
struct tagMOD {
    char field_0[0x2c8];
    IdScopeManager *scope;
    rwlock *scopeLock;
    char field_2d0[0xb0];
    DebugInfoClasses::ModFileHash *files;
};

// @ 0x100f8cf0 forced 0,1,3/2
extern "C" void __fastcall DbgInitIdScopeManager(tagMOD *module)
{
    char *storage = getmem(4, sizeof(IdScopeManager));
    module->scope = storage ? new (storage) IdScopeManager(module) : 0;
    module->scopeLock = HeapAllocate<rwlock>();
}

// @ 0x1018cea0 forced prio lock last; reg name ebx; reg kind edi; reg id esi; reg t128 esi; reg t131 eax
extern "C" unsigned long __fastcall DbgNewSourceFile(const char *name, unsigned char kind,
                                                     unsigned char size, unsigned char *checksum)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    unsigned long id = tlsContext.module->files->AddSourceFile(name, kind, size, checksum);
    lock->Release();
    return id;
}

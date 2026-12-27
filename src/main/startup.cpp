// build: /Ob1
#include "workers.h"
#include <stdlib.h>
#include "context.h"

class ValidateNoWorkerWrite;
class NoValidation;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Argc;
extern AccessControlled<unsigned short **, ValidateNoWorkerWrite> Argv;

// @ 0x100f9700 exact
unsigned short *__cdecl nextword()
{
    if (--Argc.value > 0)
        return *++Argv.value;
    return 0;
}

struct tagMOD {
    tagMOD *next;
    void *context;
    char field_8[0x380];
    unsigned char ilFlags;
    char field_389[15];
    unsigned char targetFlags;
};
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;

// @ 0x100fbca0 exact
bool CompileTargetsWinRT()
{
    for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
        tlsContext.moduleName = mod->context;
        if (mod->targetFlags & 8)
            return true;
    }
    return false;
}

// @ 0x100f2d80 exact
bool CompileTargetsClr()
{
    for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
        tlsContext.moduleName = mod->context;
        if (mod->targetFlags & 2)
            return true;
    }
    return false;
}

struct tagILMAP {
    void *mapping;
    void *data;
};
void ilmap_close(tagILMAP *);

// @ 0x100faeb0 forced 0,1,3,4,5,2
void IlClose(tagILMAP *map)
{
    if (map->data) {
        if (tlsContext.module->ilFlags & 1)
            free(map->data);
        else
            ilmap_close(map);
        map->mapping = 0;
        map->data = 0;
    }
}

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x80];
    tagSYMBOL *nextEntry;
    char field_84[0x36];
    int field_ba;
};
#pragma pack(pop)
template<class T> class WorkQueueBase {
public:
    void Enqueue(T);
};
class WorkQueue : public WorkQueueBase<tagSYMBOL *> {};
extern AccessControlled<WorkQueue *, ValidateNoWorkerWrite> g_WorkQueue;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;

// @ 0x100f2ce0 forced 0,4,1,3,2,5
int BuildInitialWorklist()
{
    int count = 0;
    for (tagSYMBOL *entry = Eentry_list.value; entry; entry = entry->nextEntry) {
        if (!entry->field_ba) {
            g_WorkQueue.value->Enqueue(entry);
            ++count;
        }
    }
    return count;
}

struct FunctionList {
    tagSYMBOL *function;
    FunctionList *next;
};
struct tagRICHTYPE {
    int field_0;
    unsigned char kind;
    char field_5[0x17];
    FunctionList *functions;
};
namespace TypeSystem {
tagRICHTYPE *EnclosingAggregateTypeOfFunction(tagRICHTYPE *);
}
char *getmem(unsigned, unsigned);

// @ 0x100fcda0 exact
void AddFunctionToEnclosingAggregateType(tagSYMBOL *function, tagRICHTYPE *type)
{
    if (type->kind == 8)
        return;
    tagRICHTYPE *owner = TypeSystem::EnclosingAggregateTypeOfFunction(type);
    if (owner) {
        FunctionList *item = (FunctionList *)getmem(0x22, sizeof(FunctionList));
        item->function = function;
        item->next = owner->functions;
        owner->functions = item;
    }
}

extern "C" long __cdecl _InterlockedOr(volatile long *, long);
#pragma intrinsic(_InterlockedOr)
class InterlockedBoolean {
public:
    volatile long value;
    bool CheckAndSet();
};
extern InterlockedBoolean g_103e7fd8;               // whether the cleanup has begun

// The only instance used by this build is the process-wide flag.
// @ 0x100fb560 exact
bool InterlockedBoolean::CheckAndSet()
{
    long previous = _InterlockedOr(&g_103e7fd8.value, 1);
    return static_cast<bool>(previous);
}

class rwlock;
extern rwlock *global_symtab_lock, *SsrMapLock, *ErrorReportingLock;
extern rwlock *DbLogOutputLock, *ListingBufferSpillLock, *LtcgNonICFCandidateLock;
template<class T> T *HeapAllocate();

// @ 0x100faac0 forced frame align pad
void create_locks()
{
    global_symtab_lock = HeapAllocate<rwlock>();
    SsrMapLock = HeapAllocate<rwlock>();
    ErrorReportingLock = HeapAllocate<rwlock>();
    DbLogOutputLock = HeapAllocate<rwlock>();
    ListingBufferSpillLock = HeapAllocate<rwlock>();
    LtcgNonICFCandidateLock = HeapAllocate<rwlock>();
}

union _SLIST_HEADER { unsigned __int64 alignment; };
extern "C" __declspec(dllimport) void __stdcall InitializeSListHead(_SLIST_HEADER *);
struct MEMALLO {
    typedef std::vector<MEMALLO *, UTCPoolAllocator<48, MEMALLO *> > Allocators;
    static AccessControlled<Allocators *, ValidateNoWorkerWrite> allocators;
    static AccessControlled<_SLIST_HEADER, NoValidation> FreedPools;
    char field_0[0x3ac];
    unsigned long worker;
    static void RegisterAllocator(MEMALLO *, unsigned long);
};

// Slot zero belongs to the main thread, whose worker number is -1.
// @ 0x100fab30 forced 0,2,1; frame align pad
void MEMALLO::RegisterAllocator(MEMALLO *allocator, unsigned long worker)
{
    allocator->worker = worker;
    if (worker == ~0UL) {
        allocators.value = HeapAllocate<Allocators>();
        allocators.value->resize(1);
        InitializeSListHead(&FreedPools.value);
    }
    allocators.value->first[worker + 1] = allocator;
}

void AllocateContext();
void ResetContext();

// @ 0x100f9a20 forced frame align pad
void InitializeMainThread()
{
    create_locks();
    AllocateContext();
    ResetContext();
    MEMALLO::RegisterAllocator(&((MEMALLO &)*tlsContext.pools), ~0UL);
}

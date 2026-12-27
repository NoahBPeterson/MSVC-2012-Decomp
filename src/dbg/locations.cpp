// build: /Oi /EHs-c-
#include <string.h>
#include <new>
#include "context.h"

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
struct BinaryLocation {
    tagSYMBOL *symbol;
    unsigned field_4;
    unsigned long offset;
    BinaryLocation *next;
};
struct tagLOCBLK {
    char field_0[0x14];
    BinaryLocation *locations;
};

// @ 0x101a4920 forced 0,3,4,1,5,6,2
void LexicalBlockUpdateBlockBinaryLocation(tagLOCBLK *block, tagSYMBOL *sym, unsigned long offset)
{
    for (BinaryLocation *p = block->locations; p; p = p->next) {
        if (p->symbol == sym) {
            p->offset = offset;
            break;
        }
    }
}

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
class MTDependencyGraph {
public:
    char field_0[8];
    bool field_8;
};
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;

// @ 0x1010b410 forced 0,1,3,4,2
bool CompilingDynamicInitializer()
{
    if (g_MTDependencyGraph.value->field_8 && (tlsContext.funcSymbol->flags & 0x400000))
        return true;
    return false;
}

namespace Stl {
class ByteStringEqualTo {
public:
    bool operator()(const char *, const char *) const;
};

// @ 0x1018d1b0 forced 0,1,2,3,4,5,7,6
bool ByteStringEqualTo::operator()(const char *lhs, const char *rhs) const
{
    return strcmp(lhs, rhs) == 0;
}
}

struct _RTL_SRWLOCK { void *ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK *);
void *p2malloc(unsigned);
class rwlock {
    _RTL_SRWLOCK lock;
    unsigned field_4, field_8;
public:
    rwlock()
    {
        InitializeSRWLock(&lock);
        field_4 = 0;
        field_8 = 0;
    }
};

template<class T> T *HeapAllocate()
{
    void *storage = p2malloc(sizeof(T));
    return storage ? new (storage) T() : 0;
}
// @ 0x100fab00 forced 0,1,3,2
template rwlock *HeapAllocate<rwlock>();

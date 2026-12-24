// @ 0x100fe1b0 forced 0,1,2,15,3,4,5,7,8,9,10,14~,6/11,12,13; frame align pad; prio t271 last
// Sets the parent region's block set: builds the set of lexical blocks that
// belong to the region opened for `parent`, walking the block chain.
// build: ltcg /EHs-c-
#include "pool.h"
#include <set>

struct tagLOCBLK {
    short id;                        // 0x00
    char field_2[6];
    tagLOCBLK *next;                 // 0x08
};
struct tagREGIONLIST;
struct HandlerInfo;
struct tagREGION {
    int id;                          // 0x00
    int kind;                        // 0x04
    void *start;                     // 0x08
    tagREGIONLIST *children;         // 0x0c
    tagREGION *parent;               // 0x10
    unsigned attributes;             // 0x14
    char field_18[8];                // 0x18
    HandlerInfo *info;               // 0x20
    int field_24;                    // 0x24
    int field_28;                    // 0x28
    unsigned field_2c;               // 0x2c
    unsigned field_30;               // 0x30
    char field_34[0x10];             // 0x34
    unsigned flags;                  // 0x44
    char field_48[0x0c];             // 0x48
    std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> > *locBlks; // 0x54
};
struct Graph;
struct tagFUNC {
    char field_0[8];
    Graph *graph;
    char field_c[0x20];
    tagREGION *root;
    tagREGIONLIST *regions;
    char field_34[0xb0];
    unsigned flags;
};
struct ThreadState {
    char pad_0[0xdcf4];
    int wvm;                                        // 0xdcf4
    char pad_dcf8[0x113f8 - 0xdcf8];
    void *rgnGraph;                                 // 0x113f8
    tagREGION *rgnCurrentParent;                    // 0x113fc
};
// Defined here, so that the link puts it at the start of the thread block.
__declspec(thread) ThreadState tls_0;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

typedef std::set<tagLOCBLK *, std::less<tagLOCBLK *>, UTCPoolAllocator<0, tagLOCBLK *> > LocBlkSet;
typedef std::_Tree_alloc<false, std::_Tree_base_types<tagLOCBLK *, UTCPoolAllocator<0, tagLOCBLK *> > > LocBlkAlloc;

// Out of line in the original.
template <> __declspec(noinline) LocBlkAlloc::_Tree_alloc(const UTCPoolAllocator<0, tagLOCBLK *> &)
{
    this->_Myhead = _Buyheadnode();
    this->_Mysize = 0;
}

template <> __declspec(noinline) std::pair<LocBlkSet::iterator, bool> LocBlkSet::insert(tagLOCBLK *const &value)
{
    return _Mybase::insert(value);
}

void RgnSetParentLocBlkSet(tagFUNC *func, tagLOCBLK *locBlk, short parent)
{
    if (!locBlk)
        return;
    if (tls_0.wvm && !FWvmSafe.value)
        return;
    if (!(*(unsigned *)(*(char **)(*(char **)func + 8) + 0x394) & 0x1000))
        return;
    tls_0.rgnCurrentParent->locBlks = new (getmem(0, sizeof(LocBlkSet))) LocBlkSet;
    tagLOCBLK *p = locBlk;
    while (p->id != parent)
        p = p->next;
    _ReadWriteBarrier();
    tls_0.rgnCurrentParent->locBlks->insert(p);
    for (p = p->next; p; p = p->next) {
        if (p->id < parent) {
            tls_0.rgnCurrentParent->locBlks->insert(p);
            parent = p->id;
        }
    }
}

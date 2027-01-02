// build: ltcg
// @ 0x100fa180 exact
// std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
//   UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > >::`scalar deleting destructor'.
// The destructor chain is the real header's: ~_Tree calls _Tidy, then ~_Tree_alloc calls
// _Freeheadnode(_Myhead). Both callees are stand-ins kept as calls: the original keeps `this`
// in ecx over the _Tidy call, so _Tidy's body must leave ecx alone (whole-program link).
// The allocator's deallocate is empty, so the delete half is gone.
#include "pool.h"
#include <map>
#include "warningtable.h"

struct tagMOD;
typedef UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > WarningAllocator;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, WarningAllocator> WarningMap;
typedef std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, WarningAllocator, false> > WarningTree;
template<> __declspec(noinline) void WarningTree::_Tidy();
typedef std::_Tree_alloc<false, std::_Tree_base_types<std::pair<tagMOD *const, WARNING_TABLE>, WarningAllocator> > WarningAlloc;
template<> __declspec(noinline) void WarningAlloc::_Freeheadnode(WarningAlloc::_Nodeptr);

// Stand-ins: the original's _Tidy is another function; these only say the callees read their
// pointer and leave ecx (this) alone, so the caller can keep this in ecx across the calls.
template<> __declspec(noinline) void WarningTree::_Tidy()
{
    (void)*reinterpret_cast<volatile char *>(this);
}
template<> __declspec(noinline) void WarningAlloc::_Freeheadnode(WarningAlloc::_Nodeptr p)
{
    (void)*reinterpret_cast<volatile char *>(p);
}

// The map is pool-allocated: freeing it is a no-op, so the scalar deleting destructor never
// reads its flag (the original has no test and no call to operator delete either).
void __cdecl operator delete(void *) throw() {}

WarningMap *subq_100fa180_p;

void subq_100fa180_probe()
{
    delete subq_100fa180_p;
}

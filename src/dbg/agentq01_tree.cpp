// Library tree member from dbg.obj.
#include "pool.h"
#include <map>

struct tagMOD;

// A map from a module and an offset to another offset, kept in pool 4.
typedef std::pair<tagMOD *, unsigned long> ModuleKey;
typedef std::pair<const ModuleKey, unsigned long> ModuleValue;
typedef std::_Tree_node<ModuleValue, void *> ModuleNode;

// The original keeps the node allocation out of line, so this one copy of the allocator's
// allocate is not inlined into its callers.
template <>
__declspec(noinline) ModuleNode *UTCPoolAllocator<4, ModuleNode>::allocate(size_type n) const
{
    return (pointer)getmem(4, n * sizeof(value_type));
}

typedef std::map<ModuleKey, unsigned long, std::less<ModuleKey>,
    UTCPoolAllocator<4, std::pair<ModuleKey, unsigned long> > > ModuleMap;

// The head node of an empty tree.
// @ 0x100f8ab0 open 88% frame: the original has no frame pointer, ours keeps one for the allocator temporary
template class std::map<ModuleKey, unsigned long, std::less<ModuleKey>,
    UTCPoolAllocator<4, std::pair<ModuleKey, unsigned long> > >;

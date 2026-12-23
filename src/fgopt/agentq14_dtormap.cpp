// @ 0x10166ad0 open 92% inline: the original passes the dead deleting-destructor flag in ecx, ours pushes 0
// @ 0x10167010 layout
// Library map members from fgopt.obj: the destructor map of Tuple* to its vectors.
#include "tuple.h"
#include "pool.h"
#include <map>
#include <vector>

struct DtorMapSorter {
    bool operator()(Tuple *, Tuple *) const;
};

typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > DtorVec;
typedef std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > > DtorMap;
typedef std::pair<Tuple *const, DtorVec> DtorEntry;
typedef std::_Tree_val<std::_Tree_simple_types<DtorEntry> > DtorTree;

// The original keeps the call to _Min instead of inlining its loop, so this one is not inlined.
template <> __declspec(noinline)
std::_Tree_node<DtorEntry, void *> *DtorTree::_Min(std::_Tree_node<DtorEntry, void *> *_Pnode)
{
    while (!_Pnode->_Isnil)
        _Pnode = _Pnode->_Left;
    return _Pnode;
}

template class std::_Tree_unchecked_const_iterator<DtorTree>;
template class std::map<Tuple *, DtorVec, DtorMapSorter, UTCPoolAllocator<8, std::pair<Tuple *, DtorVec> > >;

// @ 0x10136e70 layout
// Iterator of the pending symbol map of the interprocedural restrict analysis: unsigned long to node.
#include "nodes.h"
#include "pool.h"
#include <map>

typedef std::pair<const unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> SymbolEntry;
typedef std::_Tree_val<std::_Tree_simple_types<SymbolEntry> > SymbolTree;
typedef std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > > SymbolMap;

// The original keeps the call to _Min instead of inlining its loop, so this one is not inlined.
template <> __declspec(noinline)
std::_Tree_node<SymbolEntry, void *> *SymbolTree::_Min(std::_Tree_node<SymbolEntry, void *> *_Pnode)
{
    while (!_Pnode->_Isnil)
        _Pnode = _Pnode->_Left;
    return _Pnode;
}

template class std::_Tree_unchecked_const_iterator<SymbolTree>;
template class std::map<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, InterProceduralRestrictAnalysis::RestrictnessNode *> > >;

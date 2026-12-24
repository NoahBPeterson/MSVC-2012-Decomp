// build: ltcg
// @ 0x101be3a0 exact
// Library map member from dbg.obj: _Tree<_Tmap_traits<tagSYMBOL *, vector<unsigned long>, ...> >::_Insert_nohint.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <vector>

struct tagSYMBOL;
typedef std::vector<unsigned long> SymbolOffsets;
typedef std::pair<tagSYMBOL *const, SymbolOffsets> SymbolOffsetsEntry;
typedef std::_Tree_val<std::_Tree_simple_types<SymbolOffsetsEntry> > SymbolOffsetsVal;
typedef std::_Tree<std::_Tmap_traits<tagSYMBOL *, SymbolOffsets, std::less<tagSYMBOL *>,
    UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymbolOffsets> >, false> > SymbolOffsetsTree;

namespace std {
// Calls in the original.
template<> __declspec(noinline) bool less<tagSYMBOL *>::operator()(tagSYMBOL *const &left, tagSYMBOL *const &right) const
{
    return left < right;
}
template<> __declspec(noinline) bool _Tree_const_iterator<SymbolOffsetsVal>::operator==(
    const _Tree_const_iterator<SymbolOffsetsVal> &) const;
template<> __declspec(noinline) void SymbolOffsetsTree::_Destroy_if_not_nil(SymbolOffsetsTree::_Nodeptr node)
{
    // A stand-in: the original destroys the node's vector. What matters here is that it reads only the node.
    if (node->_Myval.second._Myfirst) {
        node->_Myval.second._Myfirst = 0;
        node->_Myval.second._Mylast = 0;
        node->_Myval.second._Myend = 0;
    }
}
}

template class std::map<tagSYMBOL *, SymbolOffsets, std::less<tagSYMBOL *>,
    UTCPoolAllocator<4, std::pair<tagSYMBOL *, SymbolOffsets> > >;

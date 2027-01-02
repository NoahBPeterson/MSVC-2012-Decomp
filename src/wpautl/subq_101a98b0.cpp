// @ 0x101a98b0 forced 0,1,3,2
// Library tree member from wpautl.obj: std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE,
//     std::less<tagMOD *>, UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> >, false>
//     >::_Copy(std::_Tree const &, std::integral_constant<bool, false>).
// The original link folded the _Min/_Max calls with _Tree_val<_Tree_simple_types<unsigned long>>
// bodies, so that instantiation is emitted as well and kept out of line.
#include "pool.h"
#include <map>
#include "warningtable.h"

struct tagMOD;
typedef std::pair<tagMOD *, WARNING_TABLE> ModWarning;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, UTCPoolAllocator<48, ModWarning> > WarningMap;
typedef std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, ModWarning>, false> > WarningTree;
typedef std::_Tree_val<std::_Tree_simple_types<std::pair<tagMOD * const, WARNING_TABLE> > > WarningVal;

template class std::_Tree_val<std::_Tree_simple_types<unsigned long> >;

template<> __declspec(noinline) WarningVal::_Nodeptr WarningVal::_Min(WarningVal::_Nodeptr _Pnode)
{
    while (!_Pnode->_Left->_Isnil)
        _Pnode = _Pnode->_Left;
    return _Pnode;
}

template<> __declspec(noinline) WarningVal::_Nodeptr WarningVal::_Max(WarningVal::_Nodeptr _Pnode)
{
    while (!_Pnode->_Right->_Isnil)
        _Pnode = _Pnode->_Right;
    return _Pnode;
}

template void WarningTree::_Copy<std::integral_constant<bool, false> >(
    const WarningTree &, std::integral_constant<bool, false>);

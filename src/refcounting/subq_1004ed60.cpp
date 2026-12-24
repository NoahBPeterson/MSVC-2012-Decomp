// @ 0x1004ed60 forced 0,1,3,2; frame align on
// std::map<int, RefLifetimeInfo *, std::less<int>,
//     UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > >::operator[]
// from refcounting.obj. The insert stays a call in the original, so it goes
// through a forced-inline wrapper with inline_depth(0).
#include "pool.h"
#include <map>

struct RefLifetimeInfo { char field_0[0x24]; };

typedef std::_Tree<std::_Tmap_traits<int, RefLifetimeInfo *, std::less<int>,
    UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> >, false> > RefLifetimeTree;

#pragma inline_depth(0)
__forceinline RefLifetimeInfo *&InsertHint(RefLifetimeTree *tree, RefLifetimeTree::iterator &where, std::pair<int, RefLifetimeInfo *> &val)
{ return tree->insert(where, static_cast<std::pair<int, RefLifetimeInfo *> &&>(val))._Ptr->_Myval.second; }
#pragma inline_depth()

namespace std {
template <>
RefLifetimeInfo *&map<int, RefLifetimeInfo *, less<int>,
    UTCPoolAllocator<8, pair<int, RefLifetimeInfo *> > >::operator[](const int &_Keyval)
{
    iterator _Where = this->lower_bound(_Keyval);
    if (_Where != this->end() && !this->_Getcomp()(_Keyval, this->_Key(_Where._Mynode())))
        return (_Where->second);
    pair<int, RefLifetimeInfo *> _Val(_Keyval, mapped_type());
    return InsertHint(this, _Where, _Val);
}
} // namespace std

typedef std::map<int, RefLifetimeInfo *, std::less<int>,
    UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > > RefLifetimeMap;

// emit the operator[] with the exact public name
RefLifetimeInfo *&(RefLifetimeMap::*g_GetRefLifetime)(const int &) = &RefLifetimeMap::operator[];

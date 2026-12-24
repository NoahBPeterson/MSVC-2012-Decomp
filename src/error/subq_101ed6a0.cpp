// @ 0x101ed6a0 exact
// build: ltcg
// std::_Tree<_Tmap_traits<tagMOD *, WARNING_TABLE, ...> >::_Insert_nohint<value_type &, _Tree_node *>
// from error.obj: the insert template with a node already built.
// The comparator and the iterator comparison are real calls in the original, so they are kept out of line.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>
#include <utility>
#include <stdlib.h>

struct tagMOD;
class WARNING_TABLE { public: int data[631]; };

typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;

typedef std::_Tree_node<std::pair<tagMOD *const, WARNING_TABLE>, void *> WarningNode;

// Pool 48 is the ordinary heap: its nodes are freed one by one.
template<>
inline void UTCPoolAllocator<48, WarningNode>::deallocate(WarningNode *node, size_type) const
{
    free(node);
}

namespace std {

typedef _Tree_simple_types<std::pair<tagMOD *const, WARNING_TABLE> > WarningValTypes;
typedef _Tree_val<WarningValTypes> WarningVal;

template<>
struct less<tagMOD *> {
    __declspec(noinline) bool operator()(tagMOD *const &_Left, tagMOD *const &_Right) const
    {
        return _Left < _Right;
    }
};

template<>
bool _Tree_const_iterator<WarningVal>::operator==(const _Tree_const_iterator<WarningVal> &) const;

// Seed the COMDATs the original link folded our calls into, so the same names survive.
template class _String_const_iterator<_String_val<_Simple_types<char> > >;
template struct less<unsigned int>;

}

template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > >;

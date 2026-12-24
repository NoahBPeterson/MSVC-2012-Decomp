// build: ltcg
// @ 0x10093e90 forced 0,1,25,2,5,6,7,22,24,8,9,10,12,21,11,19,13/3,4,14,15,16,17,18,20,23; prio _hint$1 first; prio _this$1 first; reg _this$1 ebx; reg _hint$1 esi; reg _near$1 edi; reg _near$2 edi
// Library tree member from error.obj: _Tree<...WARNING_TABLE...>::_Insert_hint<value_type &, _Nodeptr>.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <xmemory>

// "map/set<T> too long": the original's merged string, named by its address.
extern const char g_1002793c[];
#define _Xlength_error(x) _Xlength_error((const char *)g_1002793c)
#include <map>
#undef _Xlength_error
#include <stdlib.h>
#include <utility>
#include <intrin.h>

extern const char g_1002793c[] = "map/set<T> too long";

struct tagMOD;
class WARNING_TABLE { public: int data[631]; };

typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;
typedef std::pair<tagMOD *const, WARNING_TABLE> WarningEntry;
typedef std::_Tree_node<WarningEntry, void *> WarningNode;
typedef std::_Tree_val<std::_Tree_simple_types<WarningEntry> > WarningTreeVal;

// Pool 48 is the ordinary heap: its nodes are freed one by one.
template<>
inline void UTCPoolAllocator<48, WarningNode>::deallocate(WarningNode *node, size_type) const
{
    free(node);
}

// The original calls both of these out of line, under the names of the instantiations they were folded with
// (less<unsigned int> and the string iterator's operator==).
namespace std {
template <> __declspec(noinline) bool less<unsigned int>::operator()(
    const unsigned int &left, const unsigned int &right) const
{
    return left < right;
}

template <> __declspec(noinline) bool _String_const_iterator<_String_val<_Simple_types<char> > >::operator==(
    const _String_const_iterator<_String_val<_Simple_types<char> > > &right) const
{
    return this->_Ptr == right._Ptr;
}

template <> __forceinline bool less<tagMOD *>::operator()(tagMOD *const &left, tagMOD *const &right) const
{
    return ((const less<unsigned int> *)this)->operator()((const unsigned int &)left, (const unsigned int &)right);
}

// Only declared: the call may then read any variable whose address it could have, so the zero that `near` is
// constructed with stays a store, as in the original.
typedef _Tree_unchecked_const_iterator<WarningTreeVal, _Iterator_base0> WarningPosition;
template <> WarningPosition &WarningPosition::operator--();

template <> __forceinline bool _Tree_const_iterator<WarningTreeVal>::operator==(
    const _Tree_const_iterator<WarningTreeVal> &right) const
{
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > Folded;
    return ((const Folded *)this)->operator==((const Folded &)right);
}
}

typedef std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> >, false> > WarningTree;

// The library's hint insert for a tree without duplicate keys.
template<> template<>
WarningTree::iterator WarningTree::_Insert_hint<WarningEntry &, WarningNode *>(
    const_iterator where, WarningEntry &value, WarningNode *node)
{
    const_iterator near;
    if (size() == 0)
        return _Insert_at(true, _Myhead, value, node);
    if (where == begin()) {
        if (_Getcomp()(value.first, _Key(where._Mynode())))
            return _Insert_at(true, where._Mynode(), value, node);
    } else if (where == end()) {
        if (_Getcomp()(_Key(_Rmost()), value.first))
            return _Insert_at(false, _Rmost(), value, node);
    } else {
        WarningNode *hint;
        if (_Getcomp()(value.first, _Key(hint = where._Mynode()))
            && _Getcomp()(_Key((--(near = const_iterator(hint, this)))._Mynode()), value.first)) {
            if (_Isnil(_Right(near._Mynode())))
                return _Insert_at(false, near._Mynode(), value, node);
            return _Insert_at(true, hint, value, node);
        }
        if (_Getcomp()(_Key(hint), value.first)
            && (++(near = const_iterator(hint, this)) == end() || _Getcomp()(value.first, _Key(near._Mynode())))) {
            if (_Isnil(_Right(hint)))
                return _Insert_at(false, hint, value, node);
            return _Insert_at(true, near._Mynode(), value, node);
        }
    }
    return _Insert_nohint(false, value, node).first;
}

template class std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
    UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > >;

void InsertWithHint(WarningMap &m, WarningMap::iterator where, WarningMap::value_type &v)
{
    m.insert(where, v);
}

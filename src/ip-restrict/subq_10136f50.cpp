// build: ltcg
// @ 0x10136f50 forced 0,1,2,3,25,4,5,6,7,8,9,10,11,12,13,14,15,16,17/18,19,20,21,22,23,24; prio _hint$1 first; prio _this$1 first; reg _this$1 ebx; reg _hint$1 esi; reg _near$1 edi; reg _near$2 edi; shrinkwrap off
// Library tree member from ip-restrict.obj: the hinted insert of the restrictness map.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <xmemory>

// "map/set<T> too long": the original's merged string, named by its address.
extern const char g_1002793c[];
#define _Xlength_error(x) _Xlength_error((const char *)g_1002793c)
#include <map>
#undef _Xlength_error
#include <utility>
#include <intrin.h>

extern const char g_1002793c[] = "map/set<T> too long";

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode;
}
using InterProceduralRestrictAnalysis::RestrictnessNode;

typedef std::map<unsigned long, RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, RestrictnessNode *> > > SymbolMap;
typedef std::pair<const unsigned long, RestrictnessNode *> SymbolEntry;
typedef std::_Tree_node<SymbolEntry, void *> SymbolNode;
typedef std::_Tree_val<std::_Tree_simple_types<SymbolEntry> > SymbolTreeVal;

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

template <> __forceinline bool less<unsigned long>::operator()(const unsigned long &left, const unsigned long &right) const
{
    return ((const less<unsigned int> *)this)->operator()(reinterpret_cast<const unsigned int &>(left),
        reinterpret_cast<const unsigned int &>(right));
}

// Only declared: the call may then read any variable whose address it could have, so the zero that `near` is
// constructed with stays a store, as in the original.
typedef _Tree_unchecked_const_iterator<SymbolTreeVal, _Iterator_base0> SymbolPosition;
template <> SymbolPosition &SymbolPosition::operator--();

template <> __forceinline bool _Tree_const_iterator<SymbolTreeVal>::operator==(
    const _Tree_const_iterator<SymbolTreeVal> &right) const
{
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > Folded;
    return ((const Folded *)this)->operator==((const Folded &)right);
}
}

typedef std::_Tree<std::_Tmap_traits<unsigned long, RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, RestrictnessNode *> >, false> > SymbolTree;

// The library's hint insert for a tree without duplicate keys.
template<> template<>
SymbolTree::iterator SymbolTree::_Insert_hint<SymbolEntry &, SymbolNode *>(
    const_iterator where, SymbolEntry &value, SymbolNode *node)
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
        SymbolNode *hint;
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

template class std::map<unsigned long, RestrictnessNode *, std::less<unsigned long>,
    UTCPoolAllocator<45, std::pair<unsigned long, RestrictnessNode *> > >;

void InsertWithHint(SymbolMap &m, SymbolMap::iterator where, SymbolMap::value_type &v)
{
    m.insert(where, v);
}

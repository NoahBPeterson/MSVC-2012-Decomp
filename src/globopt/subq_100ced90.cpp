// build: ltcg
// @ 0x100ced90 forced 0,4,8,9,10,7,3,25,11,12,13,14,15,16,2,1,5,6,17/18,19,20,21,22,23,24; reg _this$1 ebx; reg _hint$1 esi; reg _value$1#2 edi; reg _near$2 edi; reg k0 edi; recalc k0#1 off; reg t524 eax; reg t525 ecx; shrinkwrap off
// Library tree member from globopt.obj: the hinted insert of the tagBV map.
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

struct tagBV;

typedef std::map<unsigned int, tagBV *, std::less<unsigned int>,
    UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > > BvMap;
typedef std::pair<const unsigned int, tagBV *> BvEntry;
typedef std::_Tree_node<BvEntry, void *> BvNode;
typedef std::_Tree_val<std::_Tree_simple_types<BvEntry> > BvTreeVal;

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

// Only declared: the call may then read any variable whose address it could have, so the zero that `near` is
// constructed with stays a store, as in the original.
typedef _Tree_unchecked_const_iterator<BvTreeVal, _Iterator_base0> BvPosition;
template <> BvPosition &BvPosition::operator--();

template <> __forceinline bool _Tree_const_iterator<BvTreeVal>::operator==(
    const _Tree_const_iterator<BvTreeVal> &right) const
{
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > Folded;
    return ((const Folded *)this)->operator==((const Folded &)right);
}
}

typedef std::_Tree<std::_Tmap_traits<unsigned int, tagBV *, std::less<unsigned int>,
    UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> >, false> > BvTree;

// Reads the key before the comparison: the original loads it into a register there.
static __forceinline unsigned KeyOf(const BvEntry &entry)
{
    unsigned key = entry.first;
    __assume(&entry != 0);
    return key;
}

// The library's hint insert for a tree without duplicate keys. The three comparisons on the hot paths are written out
// because the original has them inline; the other three are calls.
template<> template<>
BvTree::iterator BvTree::_Insert_hint<BvEntry &, BvNode *>(
    const_iterator where, BvEntry &value, BvNode *node)
{
    const_iterator near;
    if (size() == 0)
        return _Insert_at(true, _Myhead, value, node);
    BvNode *hint = where._Mynode();
    if (hint == _Lmost()) {
        if (_Getcomp()(value.first, _Key(hint)))
            return _Insert_at(true, hint, value, node);
    } else if (hint == _Myhead) {
        if (_Key(_Rmost()) < value.first)
            return _Insert_at(false, _Rmost(), value, node);
    } else {
        if (value.first < _Key(hint)
            && _Key((--(near = const_iterator(hint, this)))._Mynode()) < KeyOf(value)) {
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

template class std::map<unsigned int, tagBV *, std::less<unsigned int>,
    UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;

void InsertWithHint(BvMap &m, BvMap::iterator where, BvMap::value_type &v)
{
    m.insert(where, v);
}

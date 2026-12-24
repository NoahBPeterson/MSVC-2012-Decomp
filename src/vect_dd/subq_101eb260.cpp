// std::map<tagDDSortedReferences *, std::pair<int, int> >::_Insert_hint from vect_dd.obj.
// build: ltcg /Zc:wchar_t- /D_HAS_EXCEPTIONS=0
// @ 0x101eb260 exact
#include <map>
#include <string>
#include "pool.h"

struct tagDDSortedReferences;

// Written by the stand-in store in operator++ below.
extern const void *lastAdvanced;

namespace std {

typedef std::pair<tagDDSortedReferences *const, std::pair<int, int> > RefsEntry;
typedef _Tree_val<_Tree_simple_types<RefsEntry> > RefsVal;
typedef _Tree_unchecked_const_iterator<RefsVal, _Iterator_base0> RefsUncheckedIt;
typedef _Tree_const_iterator<RefsVal> RefsConstIt;
typedef _Tree_iterator<RefsVal> RefsIt;
typedef _Tree_node<RefsEntry, void *> RefsNode;
typedef _Tmap_traits<tagDDSortedReferences *, std::pair<int, int>, less<tagDDSortedReferences *>,
    UTCPoolAllocator<33, std::pair<tagDDSortedReferences *, std::pair<int, int> > >, false> RefsTraits;
typedef _Tree<RefsTraits> RefsTree;

// The original calls these out of line; their bodies are in the file so that the
// whole-program build knows they leave the tree alone.
template<> __declspec(noinline) bool less<unsigned int>::operator()(
    const unsigned int &_Left, const unsigned int &_Right) const
{
    return _Left < _Right;
}

template<> __declspec(noinline) bool _String_const_iterator<_String_val<_Simple_types<char> > >::operator==(
    const _String_const_iterator<_String_val<_Simple_types<char> > > &_Right) const
{
    return this->_Ptr == _Right._Ptr;
}

// less<tagDDSortedReferences *> and the tree iterator's compare were folded with the two above.
template<> __forceinline bool less<tagDDSortedReferences *>::operator()(
    tagDDSortedReferences *const &_Left, tagDDSortedReferences *const &_Right) const
{
    return ((const less<unsigned int> *)this)->operator()((const unsigned int &)_Left, (const unsigned int &)_Right);
}

template<> __forceinline bool RefsConstIt::operator==(const RefsConstIt &_Right) const
{
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > Folded;
    return ((const Folded *)this)->operator==((const Folded &)_Right);
}

// The library's body: with it here the link knows that the caller's locals stay as they are over the call.
template<> __declspec(noinline) RefsUncheckedIt &RefsUncheckedIt::operator--()
{
    if (RefsTree::_Isnil(_Ptr))
        _Ptr = RefsTree::_Right(_Ptr);
    else if (!RefsTree::_Isnil(RefsTree::_Left(_Ptr)))
        _Ptr = RefsTree::_Max(RefsTree::_Left(_Ptr));
    else
        {
        _Nodeptr _Pnode;
        while (!RefsTree::_Isnil(_Pnode = RefsTree::_Parent(_Ptr))
            && _Ptr == RefsTree::_Left(_Pnode))
            _Ptr = _Pnode;
        if (!RefsTree::_Isnil(_Pnode))
            _Ptr = _Pnode;
        }
    return *this;
}

// The library's body plus one store: the caller keeps the store of the default-constructed _Next only when the link
// sees that _Next's address gets out; what let it out in the original is not known.
template<> __declspec(noinline) RefsUncheckedIt &RefsUncheckedIt::operator++()
{
    lastAdvanced = this;    // stand-in: lets the address out
    if (RefsTree::_Isnil(_Ptr))
        ;
    else if (!RefsTree::_Isnil(RefsTree::_Right(_Ptr)))
        _Ptr = RefsTree::_Min(RefsTree::_Right(_Ptr));
    else
        {
        _Nodeptr _Pnode;
        while (!RefsTree::_Isnil(_Pnode = RefsTree::_Parent(_Ptr))
            && _Ptr == RefsTree::_Right(_Pnode))
            _Ptr = _Pnode;
        _Ptr = _Pnode;
        }
    return *this;
}

// The instantiation the original keeps as its own function.
template RefsIt RefsTree::_Insert_hint<RefsEntry &, RefsNode *>(RefsConstIt, RefsEntry &, RefsNode *);

}

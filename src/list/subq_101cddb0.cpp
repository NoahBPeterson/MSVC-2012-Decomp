// build: ltcg
// @ 0x101cddb0 exact
// std::map<tagMOD *, ListerSet>::_Insert_hint from list.obj.
#define _HAS_EXCEPTIONS 0
#include "fleet/list_s050.h"
#include <map>
#include <set>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::pair<tagMOD *const, ListerSet> ModEntry;
typedef std::_Tree_val<std::_Tree_simple_types<ModEntry> > ModTreeVal;

// Written by the stand-in for operator++ below.
extern const void *lastAdvanced;

// The original calls both of these out of line, under the names of the instantiations they were folded with
// (less<unsigned int> and the string iterator's operator==). With both bodies here the link knows that they change
// nothing, and the caller keeps the head node and the hint in registers over the calls, as the original does.
namespace std {
template <> __declspec(noinline) bool less<unsigned int>::operator()(
    const unsigned int &left, const unsigned int &right) const
{
    return left < right;
}

template <> __declspec(noinline) bool _String_const_iterator<_String_val<_Simple_types<char> > >::operator==(
    const _String_const_iterator<_String_val<_Simple_types<char> > > &right) const
{
    return _Ptr == right._Ptr;
}

// A stand-in: it steps to the next node, and stores the iterator's address, which the original need not do. The caller
// keeps the store of the default-constructed _Next only when the link sees that _Next's address gets out; what let it
// out in the original is not known.
template <> __declspec(noinline) _Tree_unchecked_const_iterator<ModTreeVal, _Iterator_base0> &
_Tree_unchecked_const_iterator<ModTreeVal, _Iterator_base0>::operator++()
{
    lastAdvanced = this;
    if (ModTreeVal::_Isnil(_Ptr))
        ;
    else if (!ModTreeVal::_Isnil(ModTreeVal::_Right(_Ptr)))
        _Ptr = ModTreeVal::_Min(ModTreeVal::_Right(_Ptr));
    else {
        _Nodeptr node;
        while (!ModTreeVal::_Isnil(node = ModTreeVal::_Parent(_Ptr)) && _Ptr == ModTreeVal::_Right(node))
            _Ptr = node;
        _Ptr = node;
    }
    return *this;
}

template <> __forceinline bool less<tagMOD *>::operator()(tagMOD *const &left, tagMOD *const &right) const
{
    return ((const less<unsigned int> *)this)->operator()((const unsigned int &)left, (const unsigned int &)right);
}

template <> __forceinline bool _Tree_const_iterator<ModTreeVal>::operator==(
    const _Tree_const_iterator<ModTreeVal> &right) const
{
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > Folded;
    return ((const Folded *)this)->operator==((const Folded &)right);
}
}

template class std::map<tagMOD *, ListerSet, std::less<tagMOD *>, UTCPoolAllocator<8, std::pair<tagMOD *, ListerSet> > >;

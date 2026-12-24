// build: ltcg
// @ 0x101cddb0 open 98% other: the zero store and its register now match; the original keeps the head node and the hint in registers across the iterator compares, ours reads them again after each compare
// std::map<tagMOD *, ListerSet>::_Insert_hint from list.obj.
#define _HAS_EXCEPTIONS 0
#include "fleet/list_s050.h"
#include <map>
#include <set>

typedef std::set<LISTER_BUFFER *, LISTER_BUFFER::ListBufferSorter, UTCPoolAllocator<8, LISTER_BUFFER *> > ListerSet;
typedef std::pair<tagMOD *const, ListerSet> ModEntry;
typedef std::_Tree_val<std::_Tree_simple_types<ModEntry> > ModTreeVal;

// The original calls both of these out of line, under the names of the instantiations they were folded with
// (less<unsigned int> and the string iterator's operator==). The string iterator's operator== lives with the string
// code, so it is only declared here: with its body in this file the store of the default-constructed _Next goes.
namespace std {
template <> __declspec(noinline) bool less<unsigned int>::operator()(
    const unsigned int &left, const unsigned int &right) const
{
    return left < right;
}

template <> bool _String_const_iterator<_String_val<_Simple_types<char> > >::operator==(
    const _String_const_iterator<_String_val<_Simple_types<char> > > &right) const;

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

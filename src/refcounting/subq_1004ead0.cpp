// build: ltcg
// @ 0x1004ead0 forced 0,4,8,9,10,7,3,25,1,2/5,6,11,12,13,14,22,15,16,17,18,19,20,21,23,24
// std::map<int, RefLifetimeInfo *>::_Insert_hint from refcounting.obj.
#define _HAS_EXCEPTIONS 0
#include "pool.h"
#include <map>

struct RefLifetimeInfo;
typedef std::pair<const int, RefLifetimeInfo *> RefEntry;
typedef std::_Tree_val<std::_Tree_simple_types<RefEntry> > RefTreeVal;

// Written by the stand-in for operator++ below.
extern const void *lastAdvanced;

// The original calls these out of line, under the names of the instantiations they were folded with (less<int>
// and the string iterator's operator==). With the bodies here the link knows that they change nothing, and the
// caller keeps the head node and the hint in registers over the calls, as the original does.
namespace std {
template <> __declspec(noinline) bool less<int>::operator()(const int &left, const int &right) const
{
    return left < right;
}

template <> __declspec(noinline) bool _String_const_iterator<_String_val<_Simple_types<char> > >::operator==(
    const _String_const_iterator<_String_val<_Simple_types<char> > > &right) const
{
    return _Ptr == right._Ptr;
}

// A stand-in: it steps to the next node, and stores the iterator's address, which the original need not do. The
// caller keeps the store of the default-constructed iterator only when the link sees that its address gets out.
template <> __declspec(noinline) _Tree_unchecked_const_iterator<RefTreeVal, _Iterator_base0> &
_Tree_unchecked_const_iterator<RefTreeVal, _Iterator_base0>::operator++()
{
    lastAdvanced = this;
    if (RefTreeVal::_Isnil(_Ptr))
        ;
    else if (!RefTreeVal::_Isnil(RefTreeVal::_Right(_Ptr)))
        _Ptr = RefTreeVal::_Min(RefTreeVal::_Right(_Ptr));
    else {
        _Nodeptr node;
        while (!RefTreeVal::_Isnil(node = RefTreeVal::_Parent(_Ptr)) && _Ptr == RefTreeVal::_Right(node))
            _Ptr = node;
        _Ptr = node;
    }
    return *this;
}

template <> __forceinline bool _Tree_const_iterator<RefTreeVal>::operator==(
    const _Tree_const_iterator<RefTreeVal> &right) const
{
    typedef _String_const_iterator<_String_val<_Simple_types<char> > > Folded;
    return ((const Folded *)this)->operator==((const Folded &)right);
}
}

template class std::map<int, RefLifetimeInfo *, std::less<int>,
    UTCPoolAllocator<8, std::pair<int, RefLifetimeInfo *> > >;

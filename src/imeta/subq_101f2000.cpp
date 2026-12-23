// std::deque<unsigned int>::end from imeta.obj.
// The original builds the iterator's _Deque_const_iterator base with an
// out-of-line call; the base constructor is pinned noinline to keep that call.
#include <deque>

namespace std {

// The original keeps this call: the iterator base constructor is not
// inlined into end().
template <>
__declspec(noinline)
_Deque_const_iterator<_Deque_val<_Deque_simple_types<unsigned int> > >::
_Deque_const_iterator(unsigned int _Off, const _Container_base12 *_Pdeque)
{
	_Setcont((_Deque_val<_Deque_simple_types<unsigned int> > *)_Pdeque);
	_Myoff = _Off;
}

}

// @ 0x101f2000 exact
template class std::deque<unsigned int, std::allocator<unsigned int> >;

// std::deque<unsigned int>::push_back from imeta.obj.
// build: ltcg
#define _DEBUG 1
#include <deque>

namespace std {
// The original keeps this call: construct is not inlined into push_back.
template <>
__declspec(noinline)
void allocator<unsigned int>::construct(unsigned int *_Ptr,
	const unsigned int& _Val)
	{	// construct object at _Ptr with value _Val
	::new ((void *)_Ptr) unsigned int(_Val);
	}
}

// @ 0x101f2040 exact
template class std::deque<unsigned int, std::allocator<unsigned int> >;

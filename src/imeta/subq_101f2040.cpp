// std::deque<unsigned int>::push_back from imeta.obj.
// build: ltcg
// The original's containers told their base class that iterators are out of date, which these headers do only for debugging.
// The rest of the program is not made for debugging, so its library has nothing to report an error with.
#define _DEBUG 1
#define _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH
#define _ALLOW_RUNTIME_LIBRARY_MISMATCH
#pragma comment(linker, "/alternatename:__imp_?_Debug_message@std@@YAXPB_W0I@Z=__imp__abort")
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
template void std::deque<unsigned int, std::allocator<unsigned int> >::push_back(const unsigned int &);

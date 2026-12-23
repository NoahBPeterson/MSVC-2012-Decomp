// build: ltcg
// @ 0x101c3020 exact
// Library map member from globopt.obj.
#include "pool.h"
#include <map>
#include <utility>

struct tagBV;

typedef std::map<unsigned int, tagBV *, std::less<unsigned int>, UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > > BvMap;

namespace std {
template<>
__declspec(noinline) void _Alloc_construct::_Fn<
    UTCPoolAllocator<13, _Tree_node<std::pair<unsigned int const, tagBV *>, void *> >,
    std::pair<unsigned int const, tagBV *>,
    std::pair<unsigned int, tagBV *> >(
        _Wrap_int,
        UTCPoolAllocator<13, _Tree_node<std::pair<unsigned int const, tagBV *>, void *> > &,
        std::pair<unsigned int const, tagBV *> *_Ptr,
        std::pair<unsigned int, tagBV *> &&_Val)
{   // construct the value at _Ptr; never throws
    ::new (static_cast<void *>(_Ptr)) std::pair<unsigned int const, tagBV *>(std::move(_Val));
}
}

template class std::map<unsigned int, tagBV *, std::less<unsigned int>, UTCPoolAllocator<13, std::pair<unsigned int, tagBV *> > >;

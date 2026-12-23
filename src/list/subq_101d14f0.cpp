// Library string members from list.obj.
#include "fleet/list_s050.h"
#include <string>

// list.obj's erase(_Off, _Count) is c2's constant-argument clone for (0, 0): assign's
// self-assignment branch calls erase(0, _Roff) with _Roff folded to 0, so the body is
// [_Mysize - 0 <= 0] -> _Eos(0), and the callers push dead arguments.
// @ 0x101d14f0 exact
template<>
ListerString& ListerString::erase(ListerString::size_type _Off, ListerString::size_type _Count)
{
    if (this->_Mysize <= 0)
        this->_Eos(0);
    return *this;
}

// the address of the specialization keeps it in the object
ListerString& (ListerString::*subq_101d14f0_erase_fn)(ListerString::size_type,
                                                       ListerString::size_type) = &ListerString::erase;

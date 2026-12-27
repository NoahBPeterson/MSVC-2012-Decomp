// @ 0x101ee0c0 exact
// std::_Allocate<unsigned int>: the original allocates through the operator new
// import slot of the DLL (the toolchain's <new> declares it without dllimport).
#include <memory>
#include <new>
#include "imports.h"

// The operator new import slot of the DLL.

namespace std {

template <> unsigned int *_Allocate<unsigned int>(size_t _Count, unsigned int *) {
    void *_Ptr = 0;
    if (_Count == 0)
        ;
    else if (((size_t)(-1) / sizeof(unsigned int) < _Count) ||
             (_Ptr = imported_new(_Count * sizeof(unsigned int))) == 0)
        _Xbad_alloc();
    return (unsigned int *)_Ptr;
}

}

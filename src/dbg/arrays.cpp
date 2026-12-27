// Inline storage and typed appends for CodeView records.
#include "buffer.h"

struct CV_Line_t {
    unsigned long offset;
    unsigned long flags;
};

namespace CPPCollectionClasses {

template<int Bytes, class Alloc>
Buffer<Bytes, Alloc>::Buffer()
{
    this->length = 0;
    this->data = storage;
    this->ownsBuffer = 0;
    this->size = Bytes;
}

// @ 0x100ffc90 exact
template Buffer<1024, PoolAlloc0>::Buffer();
// @ 0x100ffcb0 exact
template Buffer<2048, PoolAlloc0>::Buffer();
// @ 0x100fe420 exact
template Buffer<6144, PoolAlloc4>::Buffer();
// @ 0x100fefc0 exact
template Buffer<4096, PoolAlloc4>::Buffer();
template Buffer<4096, PoolAlloc0>::Buffer();                // the linker keeps one copy of the two

template<class T, int N, class Alloc>
void Array<T, N, Alloc>::Append(const T items[], unsigned n)
{
    GrowableBuffer<Alloc>::Append(items, n * sizeof(T), 0);
    count += n;
}

// @ 0x1018d370 exact
template void Array<unsigned char, 4096, PoolAlloc4>::Append(const unsigned char &);
// @ 0x101a05b0 exact
template void Array<CV_Line_t, 256, PoolAlloc0>::Append(const CV_Line_t &);
// @ 0x100feee0 exact
template void Array<unsigned char, 1024, PoolAlloc0>::Append(const unsigned char &);
// @ 0x100fe480 exact
template void Array<char, 4096, PoolAlloc4>::Append(const char [], unsigned);
template void Array<unsigned char, 4096, PoolAlloc4>::Append(const unsigned char [], unsigned);     // and of these
// @ 0x101a8740 exact
template void Array<unsigned char, 4096, PoolAlloc0>::Append(const unsigned char [], unsigned);
// @ 0x10119070 exact
template void Array<unsigned char, 1024, PoolAlloc0>::Append(const unsigned char [], unsigned);

}

namespace CodeViewInfo {
class DecoratedItemId {
    unsigned long id;
public:
    DecoratedItemId(bool decorated, unsigned long value);
};

// @ 0x1018bbe0 forced 0,2,1
DecoratedItemId::DecoratedItemId(bool decorated, unsigned long value)
{
    if (decorated)
        value |= 0x80000000;
    id = value;
}
}

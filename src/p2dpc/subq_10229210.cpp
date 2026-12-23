// UTCPoolAllocatorBase::construct for sub_match elements, from p2dpc.obj.
#include <regex>
#include <utility>

template <class T> class UTCPoolAllocatorBase {
public:
    template <class U> void construct(U *const p, U &&v) const;
};

template <class T>
template <class U>
void UTCPoolAllocatorBase<T>::construct(U *const p, U &&v) const
{
    if (p != 0)
        ::new ((void *)p) U(std::forward<U>(v));
}

// @ 0x10229210 exact
template void UTCPoolAllocatorBase<std::sub_match<const char *> >::construct<std::sub_match<const char *> >(std::sub_match<const char *> *const, std::sub_match<const char *> &&) const;

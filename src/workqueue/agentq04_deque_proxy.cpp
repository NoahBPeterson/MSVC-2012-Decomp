// @ 0x100f2de0 forced frame align pad
// std::_Deque_alloc<0, std::_Deque_base_types<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> > >::_Alloc_proxy:
// the deque's proxy block. Only the parts of std::deque this member reaches are declared (as in queue.cpp).
#include "pool.h"

struct tagSYMBOL;
void *p2malloc(unsigned);

// The allocator's proxy storage is built by UTCPoolAllocatorBase::construct; the original's
// instantiation for _Container_proxy is shared (identical code) with this one.
namespace TypeSystem {
struct OriginalTR {
    int field_0;
    int field_4;
};
}
template <class T> class UTCPoolAllocatorBase {
public:
    __declspec(noinline) void construct(T *const p, const T &value) const;
};

namespace std {
struct _Container_base12 {
    void *_Myproxy;
};
struct _Container_proxy {
    _Container_base12 *_Mycont;
    void *_Myfirstiter;
};
template <class T> struct _Deque_simple_types;
template <class Types> struct _Deque_val : _Container_base12 {
    void *map;
    unsigned mapSize, first, count;
};
template <class T, class Alloc> struct _Deque_base_types;
template <bool _Al_has_storage, class Types> class _Deque_alloc;
template <class T, class Alloc>
class _Deque_alloc<false, _Deque_base_types<T, Alloc> > : public _Deque_val<_Deque_simple_types<T> > {
public:
    void _Alloc_proxy();
};

template <class T, class Alloc>
void _Deque_alloc<false, _Deque_base_types<T, Alloc> >::_Alloc_proxy()
{
    TypeSystem::OriginalTR *proxy = (TypeSystem::OriginalTR *)p2malloc(sizeof(_Container_proxy));
    this->_Myproxy = proxy;
    TypeSystem::OriginalTR value = TypeSystem::OriginalTR();
    ((UTCPoolAllocatorBase<TypeSystem::OriginalTR> *)&value)->construct(proxy, value);
    ((_Container_proxy *)this->_Myproxy)->_Mycont = this;
}

template class _Deque_alloc<false, _Deque_base_types<tagSYMBOL *, UTCPoolAllocator<48, tagSYMBOL *> > >;
}

template <class T> void UTCPoolAllocatorBase<T>::construct(T *const p, const T &value) const
{
    new (p) T(value);
}

// The construct() instantiation at 0x100f2e10 is shared (identical code) with other construct()s.
template class UTCPoolAllocatorBase<TypeSystem::OriginalTR>;

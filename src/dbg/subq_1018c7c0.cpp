// build: ltcg
// std::vector<std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >,
//             UTCPoolAllocator<4, std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > > >::_Reallocate
// from dbg.obj. Hand-declared std pieces: the original calls _Umove, size, _Destroy_range and the
// imported _Container_base0::_Orphan_all out of line.
#include <new>

namespace std {

struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

template <class T, class A> class vector;
struct _Nonscalar_ptr_iterator_tag {};
template <class A> struct _Wrap_alloc : A {};
template <class A> void _Destroy_range(typename A::pointer _First, typename A::pointer _Last, A &_Al,
    _Nonscalar_ptr_iterator_tag);

template <class T, class A>
class vector : public _Container_base0 {
public:
    typedef T *pointer;
    typedef unsigned size_type;
    __declspec(noinline) size_type size() const;
    ~vector() { if (this->_Myfirst) A().deallocate(this->_Myfirst, this->_Myend - this->_Myfirst); }
protected:
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;

    template <class Iter> pointer _Umove(Iter _First, Iter _Last, pointer _Ptr);
    void _Reallocate(size_type _Count);
    template <class U, class B> friend class vector;
};

template <class T, class A>
__declspec(noinline) typename vector<T, A>::size_type vector<T, A>::size() const
{
    return this->_Mylast - this->_Myfirst;
}

template <class T, class A>
template <class Iter>
__declspec(noinline) typename vector<T, A>::pointer vector<T, A>::_Umove(Iter _First, Iter _Last, pointer _Ptr)
{
    for (; _First != _Last; ++_First, ++_Ptr)
        new ((void *)_Ptr) T(*_First);
    return _Ptr;
}

template <class T, class A>
void vector<T, A>::_Reallocate(size_type _Count)
{
    pointer _Ptr = A().allocate(_Count);
    _Umove(this->_Myfirst, this->_Mylast, _Ptr);
    size_type _Size = size();
    pointer _First = this->_Myfirst;
    if (_First != pointer())
        {	// destroy and deallocate old array
        _Nonscalar_ptr_iterator_tag _Cat;       // empty, never stored
        _Destroy_range(_First, this->_Mylast, *(_Wrap_alloc<A> *)this, _Cat);
        A().deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
        }
    this->_Orphan_all();
    this->_Myend = _Ptr + _Count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}

} // namespace std

char *__fastcall getmem(unsigned pool, unsigned size);

template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef unsigned size_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };

    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}     // a pool is freed as a whole
    void destroy(T *p) const { p->~T(); }
};

// @ 0x1018c7c0 forced 0,2/1; conv ??$_Destroy_range@U?$_Wrap_alloc@V?$UTCPoolAllocator@$03V?$vector@KV?$UTCPoolAllocator@$03K@@@std@@@@@std@@@std@@YIXPAV?$vector@KV?$UTCPoolAllocator@$03K@@@0@0AAU?$_Wrap_alloc@V?$UTCPoolAllocator@$03V?$vector@KV?$UTCPoolAllocator@$03K@@@std@@@@@0@U_Nonscalar_ptr_iterator_tag@0@@Z dead=2
template void std::vector<std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >,
                          UTCPoolAllocator<4, std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > > >::_Reallocate(unsigned);

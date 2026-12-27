// @ 0x1023a680 forced conv ?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ dead=0
// std::vector<sub_match<const char *>, UTCPoolAllocator<8, ...>>::_Reserve from p2dpc.obj.
// Hand-declared vector: the original keeps size/_Unused_capacity/_Grow_to/_Reallocate as
// calls. The original link kept vector<char>'s _Xlen as the name of the folded body.
// _Xlength_error is declared here without noreturn so c2 cannot prove the _Xlen call
// never returns; with that proof it moves the _Xlen block after the epilogue.
#include "pool.h"

namespace std {

__declspec(dllimport) void __cdecl _Xlength_error(const char *);

template<class T> class sub_match {
public:
    const T *_first;
    const T *_last;
    bool _matched;
    char _pad[3];
};

template<class T> class allocator {
public:
    typedef T value_type;
    typedef unsigned int size_type;
};

template<class T, class Alloc> class vector {
public:
    typedef unsigned int size_type;

    T *_Myfirst;
    T *_Mylast;
    T *_Myend;

    size_type max_size() const { return (size_type)-1 / sizeof(T); }
    __declspec(noinline) size_type size() const;
    __declspec(noinline) size_type capacity() const;
    __declspec(noinline) size_type _Unused_capacity() const;

protected:
    __declspec(noinline) void _Reallocate(size_type);
    __declspec(noinline) size_type _Grow_to(size_type) const;
    __declspec(noinline) void _Xlen() const;
    __declspec(noinline) void _Reserve(size_type);

    template<class U, class V> friend class vector;
};

template<class T, class Alloc>
unsigned int vector<T, Alloc>::size() const
{
    return (size_type)(_Mylast - _Myfirst);
}

template<class T, class Alloc>
unsigned int vector<T, Alloc>::capacity() const
{
    return (size_type)(_Myend - _Myfirst);
}

template<class T, class Alloc>
unsigned int vector<T, Alloc>::_Unused_capacity() const
{
    return (size_type)(_Myend - _Mylast);
}

template<class T, class Alloc>
unsigned int vector<T, Alloc>::_Grow_to(size_type _Count) const
{   // grow by 50% or at least to _Count
    size_type _Capacity = capacity();

    _Capacity = max_size() - _Capacity / 2 < _Capacity
        ? 0 : _Capacity + _Capacity / 2;     // try to grow by 50%
    if (_Capacity < _Count)
        _Capacity = _Count;
    return (_Capacity);
}

template<class T, class Alloc>
void vector<T, Alloc>::_Reallocate(size_type _Count)
{   // move to array of exactly _Count elements
    T *_Ptr = (T *)::operator new(_Count * sizeof(T));
    T *_Old = _Myfirst;

    size_type _Size = _Mylast - _Myfirst;
    if (_Old != (T *)0)
        ::operator delete(_Old);
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}

template<class T, class Alloc>
void vector<T, Alloc>::_Xlen() const
{
    _Xlength_error("vector<T> too long");
}

template<class T, class Alloc>
void vector<T, Alloc>::_Reserve(size_type _Count)
{   // ensure room for _Count new elements, grow exponentially
    if (_Unused_capacity() < _Count)
        {   // need more room, try to get it
        if (max_size() - size() < _Count)
            ((const vector<char, allocator<char> > *)this)->_Xlen();
        _Reallocate(_Grow_to(size() + _Count));
        }
}

template class vector<sub_match<const char *>,
                      UTCPoolAllocator<8, sub_match<const char *> > >;

}

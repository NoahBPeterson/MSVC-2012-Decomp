// build: ltcg
// @ 0x1018b430 forced frame align pad
// std::vector<tagMOD *, UTCPoolAllocator<4, tagMOD *> >::_Reallocate from dbg.obj.
// The _Umove call goes to the vector<unsigned int, UTCPoolAllocator<8, unsigned int> >
// instantiation: identical bodies, one COMDAT kept by the original link.
// _Orphan_all is an import here, so it is called through its IAT slot.

#include <new>
#include "imports.h"

struct tagMOD;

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
};


namespace std {

template <class T, class A>
class vector {
public:
    typedef T *pointer;
    typedef unsigned size_type;
protected:
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    A _Alval;

    template <class Iter> pointer _Umove(Iter _First, Iter _Last, pointer _Ptr);
    void _Reallocate(size_type _Count);
    template <class U, class B> friend class vector;
};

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
    pointer _Ptr = this->_Alval.allocate(_Count);
    reinterpret_cast<vector<unsigned int, UTCPoolAllocator<8, unsigned int> > *>(this)->_Umove(
        reinterpret_cast<unsigned int *>(this->_Myfirst),
        reinterpret_cast<unsigned int *>(this->_Mylast),
        reinterpret_cast<unsigned int *>(_Ptr));
    size_type _Size = this->_Mylast - this->_Myfirst;
    imported_OrphanAll0(this);
    this->_Myend = _Ptr + _Count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}

} // namespace std

template void std::vector<tagMOD *, UTCPoolAllocator<4, tagMOD *> >::_Reallocate(unsigned);

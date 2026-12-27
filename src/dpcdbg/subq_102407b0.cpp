// build: ltcg
// @ 0x102407b0 exact
// std::vector<unsigned long, std::allocator<unsigned long> >::_Reallocate from dpcdbg.obj.
// The original link folded identical vector<T>::_Reallocate bodies (ICF), so the kept
// COMDAT calls the unsigned int helper instantiations; those are the ones reproduced.
#include <new>
#include "imports.h"

__forceinline void __cdecl operator delete(void *p) throw() { imported_delete(p); }

namespace std {

struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

struct _Scalar_ptr_iterator_tag {};

template <class T> class allocator;
template <class A> struct _Wrap_alloc;

template <class T>
class allocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef unsigned size_type;
    template <class U> struct rebind { typedef allocator<U> other; };
    allocator() {}
    template <class U> allocator(const allocator<U> &) {}
    void deallocate(pointer _Ptr, size_type) { operator delete(_Ptr); }
};

template <class A>
struct _Wrap_alloc : A {
    _Wrap_alloc() {}
    _Wrap_alloc(const A &_Al) : A(_Al) {}
};

// The bodies are known (LTCG) but kept out of line, as in the original: the calls stay
// and the arguments nobody reads are dropped.
template <class T>
__declspec(noinline) T *_Allocate(unsigned _Count, T *)
{
    return ((T *)::operator new(_Count * sizeof(T)));
}

template <class T1, class T2, class V>
__declspec(noinline) T2 *_Uninit_move(T1 *_First, T1 *_Last, T2 *_Dest,
    _Wrap_alloc<allocator<unsigned int> > &, V *, _Scalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_First, ++_Dest)
        *_Dest = *_First;
    return (_Dest);
}

template <class T, class A>
class vector : public _Container_base0 {
public:
    typedef T *pointer;
    typedef unsigned size_type;
protected:
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    A _Alval;

    void _Reallocate(size_type _Count);
};

template <class T1, class T2>
_Scalar_ptr_iterator_tag _Ptr_cat(T1 *, T2 *)
{   // the tag is an uninitialized local, so no store is made for it
    _Scalar_ptr_iterator_tag _Cat;
    return (_Cat);
}

template <class T, class A>
void vector<T, A>::_Reallocate(size_type _Count)
{
    // The shared body was built for vector<unsigned int>: the casts below only pick
    // the helper instantiations the original calls.
    unsigned int *_Ptr = _Allocate<unsigned int>(_Count, (unsigned int *)0);
    _Uninit_move((unsigned int *)this->_Myfirst, (unsigned int *)this->_Mylast,
        _Ptr, reinterpret_cast<_Wrap_alloc<allocator<unsigned int> > &>(this->_Alval),
        (unsigned int *)0, _Ptr_cat((unsigned int *)0, (unsigned int *)0));
    size_type _Size = size_type(this->_Mylast - this->_Myfirst);
    if (this->_Myfirst != pointer())
        this->_Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
    this->_Orphan_all();
    this->_Myend = (pointer)(_Ptr + _Count);
    this->_Mylast = (pointer)(_Ptr + _Size);
    this->_Myfirst = (pointer)_Ptr;
}

} // namespace std

template void std::vector<unsigned long, std::allocator<unsigned long> >::_Reallocate(unsigned);

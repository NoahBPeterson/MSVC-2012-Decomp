// build: ltcg
// @ 0x10228700 forced 0,1,2,3,4,5,6,7,8
// std::vector<char, std::allocator<char> >::_Insert<char *> (forward range)
// from p2dpc.obj. Hand-declared std pieces: the original keeps _Grow_to, _Xlen,
// _Allocate and rotate out of line and calls _Container_base0::_Orphan_all
// through its import (the original headers had it out of line; these do not).
// _Xlength_error is noreturn as in the library headers; the original keeps the
// _Xlen call in source order, which the forced block order reproduces.
#include <new>
#include <string.h>

namespace std {

class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};

template <class _Ty>
struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef unsigned int size_type;
    typedef int difference_type;
};

template <class _Val_types>
class _Vector_val : public _Container_base0 {
public:
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::pointer pointer;
    typedef typename _Val_types::size_type size_type;
    typedef typename _Val_types::difference_type difference_type;
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
};

template <class _Myvec>
class _Vector_const_iterator {
public:
    typedef typename _Myvec::pointer pointer;
    typedef typename _Myvec::difference_type difference_type;
    _Vector_const_iterator() : _Ptr(0) {}
    _Vector_const_iterator(pointer _Parg, const void *) : _Ptr(_Parg) {}
    pointer _Ptr;
};

struct input_iterator_tag {};
struct forward_iterator_tag {};

template <class _Ty>
class allocator;

template <class _Ty, class _Alloc>
class vector;

// The vector whose _Insert this is. _Grow_to / _Xlen / _Allocate / rotate are
// the out-of-line call targets the original shows.
template <>
class vector<char, allocator<char> > : public _Vector_val<_Simple_types<char> > {
public:
    typedef _Vector_val<_Simple_types<char> > _Mybase;
    typedef char value_type;
    typedef char *pointer;
    typedef unsigned int size_type;
    typedef _Vector_const_iterator<_Mybase> const_iterator;

    size_type size() const { return this->_Mylast - this->_Myfirst; }
    size_type max_size() const { return 0xffffffff; }
    size_type _Unused_capacity() const { return this->_Myend - this->_Mylast; }

    template <class _Iter>
    __forceinline pointer _Ucopy(_Iter _First, _Iter _Last, pointer _Ptr)
    {   // the scalar _Copy_impl: one memmove, the end of the copy returned
        // (from memmove's result, as the original adds to eax)
        int _Count = _Last - _First;
        return (pointer)memmove(_Ptr, _First, _Count) + _Count;
    }

    template <class _Iter>
    __forceinline pointer _Umove(_Iter _First, _Iter _Last, pointer _Ptr)
    {
        int _Count = _Last - _First;
        return (pointer)memmove(_Ptr, _First, _Count) + _Count;
    }

protected:
    void _Xlen() const;
    size_type _Grow_to(size_type _Count) const;

public:
    template <class _Iter>
    void _Insert(const_iterator _Where, _Iter _First, _Iter _Last,
        forward_iterator_tag);
};

template <class _Ty>
_Ty *_Allocate(unsigned int _Count, _Ty *);

template <class _FwdIt>
_FwdIt rotate(_FwdIt _First, _FwdIt _Mid, _FwdIt _Last);

inline void _Distance(char *_First, char *_Last, unsigned int &_Off)
{
    _Off += _Last - _First;
}

__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char *);

} // namespace std

// The DLL imports operator delete through its IAT entry.
extern void (__cdecl *g_103fc9b0)(void *);
__forceinline void __cdecl operator delete(void *p) throw() { g_103fc9b0(p); }

__declspec(noinline)
void std::vector<char, std::allocator<char> >::_Xlen() const
{
    _Xlength_error("vector<T> too long");
}

__declspec(noinline)
std::vector<char, std::allocator<char> >::size_type
std::vector<char, std::allocator<char> >::_Grow_to(size_type _Count) const
{
    size_type _Capacity = this->_Myend - this->_Myfirst;
    _Capacity = max_size() - _Capacity / 2 < _Capacity ? 0 : _Capacity + _Capacity / 2;
    if (_Capacity < _Count)
        _Capacity = _Count;
    return _Capacity;
}

template <class _Ty>
__declspec(noinline)
_Ty *std::_Allocate(unsigned int _Count, _Ty *)
{
    if (_Count == 0)
        return 0;
    return (_Ty *)operator new(_Count * sizeof(_Ty));
}

template <class _FwdIt>
__declspec(noinline)
_FwdIt std::rotate(_FwdIt _First, _FwdIt _Mid, _FwdIt _Last)
{   // exchange the ranges [_First, _Mid) and [_Mid, _Last)
    for (_FwdIt _Next = _Mid; _First != _Next; )
        {
        if (_Next == _Last)
            return _First;
        _FwdIt _Mid2 = _Next;
        for (; _First != _Mid2 && _Next != _Last; ++_First, ++_Next)
            {
            auto _Tmp = *_First;
            *_First = *_Next;
            *_Next = _Tmp;
            }
        if (_First == _Mid2)
            _First = _Mid;
        }
    return _First;
}

template <class _Iter>
void std::vector<char, std::allocator<char> >::_Insert(
    const_iterator _Where, _Iter _First, _Iter _Last, forward_iterator_tag)
{
    size_type _Count = 0;
    _Distance(_First, _Last, _Count);

    if (_Count == 0)
        ;
    else if (_Unused_capacity() < _Count)
        {   // not enough room, reallocate
        if (max_size() - size() < _Count)
            _Xlen();    // result too long

        size_type _Capacity = _Grow_to(size() + _Count);
        pointer _Newvec = _Allocate(_Capacity, pointer());

        pointer _Ptr = _Umove(this->_Myfirst, _Where._Ptr, _Newvec); // copy prefix
        _Ptr = _Ucopy(_First, _Last, _Ptr);                          // add new stuff
        _Umove(_Where._Ptr, this->_Mylast, _Ptr);                    // copy suffix

        _Count += size();
        if (this->_Myfirst != pointer())
            {   // destroy and deallocate old array
            operator delete(this->_Myfirst);
            }

        this->_Orphan_all();
        this->_Myend = _Newvec + _Capacity;
        this->_Mylast = _Newvec + _Count;
        this->_Myfirst = _Newvec;
        }
    else
        {   // new stuff fits, append and rotate into place
        _Ucopy(_First, _Last, this->_Mylast);
        rotate(_Where._Ptr, this->_Mylast, this->_Mylast + _Count);
        this->_Mylast += _Count;
        }
}

template void std::vector<char, std::allocator<char> >::_Insert<char *>(
    std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char> > >,
    char *, char *, std::forward_iterator_tag);

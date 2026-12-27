// build: ltcg
// std::vector<unsigned long, UTCPoolAllocator<4, unsigned long>>::_Insert (forward range)
// from dbg.obj. Hand-declared std pieces: the original keeps _Umove, _Uninit_copy,
// rotate and _Grow_to out of line and calls _Container_base0::_Orphan_all through its
// import (the original headers had it out of line; these do not).
#include <new>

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

struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

template <class _Ty>
struct _Simple_types {
    typedef _Ty value_type;
};

template <class _Val>
class _Vector_val : public _Container_base0 {
public:
    typedef typename _Val::value_type value_type;
    value_type *_Myfirst;
    value_type *_Mylast;
    value_type *_Myend;
};

template <class _Val>
class _Vector_const_iterator {
public:
    typedef typename _Val::value_type value_type;
    typedef int difference_type;
    value_type *_Ptr;

    value_type &operator*() const { return *_Ptr; }
    _Vector_const_iterator &operator++() { ++_Ptr; return *this; }
    bool operator!=(const _Vector_const_iterator &_Right) const
    {
        return _Ptr != _Right._Ptr;
    }
    difference_type operator-(const _Vector_const_iterator &_Right) const
    {
        return _Ptr - _Right._Ptr;
    }
};

template <class _Val>
class _Vector_iterator : public _Vector_const_iterator<_Val> {
};

template <class _RanIt>
class move_iterator {
public:
    typedef _RanIt iterator_type;
    typedef typename _RanIt::value_type value_type;
    typedef int difference_type;

    explicit move_iterator(_RanIt _Right) : current(_Right) {}
    _RanIt base() const { return current; }
    value_type &&operator*() const { return static_cast<value_type &&>(*current); }
    move_iterator &operator++() { ++current; return *this; }
    bool operator!=(const move_iterator &_Right) const
    {
        return current != _Right.current;
    }
    difference_type operator-(const move_iterator &_Right) const
    {
        return current - _Right.base();
    }

    _RanIt current;
};

struct forward_iterator_tag {};
struct _Nonscalar_ptr_iterator_tag {
    unsigned _Value;
    _Nonscalar_ptr_iterator_tag() : _Value(0) {}
    explicit _Nonscalar_ptr_iterator_tag(unsigned _Val) : _Value(_Val) {}
};

__declspec(dllimport) void __cdecl _Xlength_error(const char *);

template <class _Alloc>
struct _Wrap_alloc : public _Alloc {
public:
    typedef typename _Alloc::value_type value_type;
    typedef typename _Alloc::pointer pointer;

    _Wrap_alloc(const _Alloc &_Al) : _Alloc(_Al) {}
    void construct(pointer _Ptr, value_type &&_Val)
    {
        ::new ((void *)_Ptr) value_type(static_cast<value_type &&>(_Val));
    }
    void destroy(pointer _Ptr) { _Ptr->~value_type(); }
};

template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Nonscalar_ptr_iterator_tag);

template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninitialized_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc &_Al)
{
    return _Uninit_copy(_First, _Last, _Dest, _Al, _Nonscalar_ptr_iterator_tag(*(unsigned *)&_Last));
}

template <class _FwdIt>
_FwdIt rotate(_FwdIt _First, _FwdIt _Mid, _FwdIt _Last);

template <class T, class Alloc>
class vector;

// The original's _Xlen call was folded by the linker onto this instantiation, so the
// call must name it (identical-code folding keeps this symbol).
template <class _Ty>
class allocator;

template <>
class vector<char, allocator<char> > {
protected:
    void _Xlen() const;
};

} // namespace std

namespace std {

template <>
class vector<unsigned long, UTCPoolAllocator<4, unsigned long> >
    : public _Vector_val<_Simple_types<unsigned long> >,
      public vector<char, allocator<char> > {
public:
    typedef unsigned long _Ty;
    typedef unsigned long value_type;
    typedef unsigned long *pointer;
    typedef unsigned size_type;
    typedef _Vector_val<_Simple_types<unsigned long> > _Myvec;
    typedef _Vector_const_iterator<_Myvec> const_iterator;
    typedef _Vector_iterator<_Myvec> iterator;

    size_type size() const { return size_type(this->_Mylast - this->_Myfirst); }
    size_type max_size() const { return size_type(-1) / sizeof (_Ty); }

protected:
    size_type capacity() const { return size_type(this->_Myend - this->_Myfirst); }
    size_type _Unused_capacity() const { return size_type(this->_Myend - this->_Mylast); }

    size_type _Grow_to(size_type _Count) const;

    template <class _Iter>
        pointer _Umove(_Iter _First, _Iter _Last, pointer _Ptr);
    template <class _Iter>
        pointer _Ucopy(_Iter _First, _Iter _Last, pointer _Ptr)
        {
            UTCPoolAllocator<4, unsigned long> _Alloc;
            _Wrap_alloc<UTCPoolAllocator<4, unsigned long> > _Alval(_Alloc);
            return _Uninitialized_copy(_First, _Last, _Ptr, _Alval);
        }

public:
    template <class _Iter>
        void _Insert(const_iterator _Where, _Iter _First, _Iter _Last, forward_iterator_tag);
};

extern int g_tooLong;

// Stands in for the original's _Xlen (which throws): _Insert keeps _Mysize in ecx over the call, so the
// link saw a callee that leaves ecx alone. With the real throw here, c2 counts ecx as lost.
__declspec(noinline)
void vector<char, allocator<char> >::_Xlen() const
{
    ++g_tooLong;
}

__declspec(noinline)
vector<unsigned long, UTCPoolAllocator<4, unsigned long> >::size_type
vector<unsigned long, UTCPoolAllocator<4, unsigned long> >::_Grow_to(size_type _Count) const
{
    size_type _Capacity = capacity();
    _Capacity = max_size() - _Capacity / 2 < _Capacity ? 0 : _Capacity + _Capacity / 2;
    if (_Capacity < _Count)
        _Capacity = _Count;
    return _Capacity;
}

template <class _Iter>
__declspec(noinline)
vector<unsigned long, UTCPoolAllocator<4, unsigned long> >::pointer
vector<unsigned long, UTCPoolAllocator<4, unsigned long> >::_Umove(_Iter _First, _Iter _Last, pointer _Ptr)
{
    UTCPoolAllocator<4, unsigned long> _Alloc;
    _Wrap_alloc<UTCPoolAllocator<4, unsigned long> > _Alval(_Alloc);
    for (; _First != _Last; ++_First, ++_Ptr)
        _Alval.construct(_Ptr, static_cast<_Ty &&>(*_First));
    return _Ptr;
}

// @ 0x101bdfb0 forced frame align pad
template <class _Iter>
void vector<unsigned long, UTCPoolAllocator<4, unsigned long> >::_Insert(
    const_iterator _Where, _Iter _First, _Iter _Last, forward_iterator_tag)
{
    size_type _Count = size_type(_Last - _First);

    if (_Count == 0)
        ;
    else if (_Unused_capacity() < _Count)
        {   // not enough room, reallocate
        size_type _Mysize = size();
        if (max_size() - _Mysize < _Count)
            _Xlen();    // result too long
        size_type _Capacity = _Grow_to(_Mysize + _Count);
        pointer _Newvec = UTCPoolAllocator<4, unsigned long>().allocate(_Capacity);
        pointer _Ptr = _Umove(this->_Myfirst, _Where._Ptr, _Newvec);
        _Ptr = _Ucopy(_First, _Last, _Ptr);
        _Umove(_Where._Ptr, this->_Mylast, _Ptr);

        _Count += size();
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

template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, *_First);
    return _Dest;
}

template <class _FwdIt>
__declspec(noinline)
_FwdIt rotate(_FwdIt _First, _FwdIt _Mid, _FwdIt _Last)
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

} // namespace std

// The exact instantiation dbg.obj has: inserting a moved range of the same vector.
template void std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >::_Insert<
    std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<unsigned long> > > > >(
    std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<unsigned long> > >,
    std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<unsigned long> > > >,
    std::move_iterator<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<unsigned long> > > >,
    std::forward_iterator_tag);

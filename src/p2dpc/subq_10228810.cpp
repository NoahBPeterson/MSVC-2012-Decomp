// build: ltcg
// @ 0x10228810 forced 0,1,2,3,4,5,6,7,8
// std::vector<char>::_Insert for a forward range of string iterators, from
// p2dpc.obj. Hand-declared std pieces: the original keeps _Xlen, _Grow_to,
// _Allocate, _Uninit_copy and rotate out of line, and calls
// _Container_base0::_Orphan_all and operator delete through their imports.
#include <cstring>

// The DLL imports operator delete through its IAT entry.
extern void (__cdecl *g_103fc9b0)(void *);

void *__cdecl operator new(unsigned);

namespace std {

// Same name and no layout: _Orphan_all is imported.
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

template <class _Ty> struct _Simple_types {
    typedef _Ty value_type;
};

template <class _Val> class _Vector_val : public _Container_base0 {
public:
    typedef typename _Val::value_type value_type;
    value_type *_Myfirst;
    value_type *_Mylast;
    value_type *_Myend;
};

template <class _Val> class _Vector_const_iterator {
public:
    typedef typename _Val::value_type value_type;
    typedef int difference_type;
    _Vector_const_iterator(value_type *_P) : _Ptr(_P) {}
    value_type *_Ptr;
    difference_type operator-(const _Vector_const_iterator &_Right) const
    {
        return _Ptr - _Right._Ptr;
    }
};

template <class _Ty> class _String_val {
public:
    typedef typename _Ty::value_type value_type;
};

template <class _Val> class _String_const_iterator {
public:
    typedef _String_const_iterator<_Val> _Myiter;
    typedef typename _Val::value_type value_type;
    typedef int difference_type;
    _String_const_iterator() : _Ptr(0) {}
    _String_const_iterator(char *_P) : _Ptr(_P) {}
    char &operator*() const { return *_Ptr; }
    _Myiter &operator++() { ++_Ptr; return *this; }
    bool operator!=(const _Myiter &) const;
    difference_type operator-(const _Myiter &_Right) const { return _Ptr - _Right._Ptr; }
    char *_Ptr;
};

template <class _Val> class _String_iterator : public _String_const_iterator<_Val> {
public:
    _String_iterator() {}
    _String_iterator(char *_P) : _String_const_iterator<_Val>(_P) {}
};

struct forward_iterator_tag {};
struct _Nonscalar_ptr_iterator_tag {};
struct _Scalar_ptr_iterator_tag {};

template <class _Ty> class allocator {
public:
    typedef _Ty value_type;
    allocator() {}
    template <class _Uty> allocator(const allocator<_Uty> &) {}
    void deallocate(_Ty *_Ptr, unsigned)
    {
        g_103fc9b0(_Ptr);
    }
};

template <class _Alloc> struct _Wrap_alloc : public _Alloc {
public:
    _Wrap_alloc(const _Alloc &_Al) : _Alloc(_Al) {}
    typedef typename _Alloc::value_type value_type;
};

template <class _Ty> _Ty *_Allocate(unsigned _Count, _Ty *);

template <class _Ty> void _Destroy(_Ty *, _Ty *) {}

template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &_Al, _Nonscalar_ptr_iterator_tag);

template <class _InIt, class _OutIt>
_Scalar_ptr_iterator_tag _Ptr_cat(_InIt *, _OutIt *)
{
    return _Scalar_ptr_iterator_tag();
}

template <class _InIt, class _OutIt>
_Nonscalar_ptr_iterator_tag _Ptr_cat(_InIt, _OutIt)
{
    _Nonscalar_ptr_iterator_tag _Cat;   // uninitialized: no store is made for the dead tag
    return _Cat;
}

template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninitialized_copy(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc &_Al)
{   // copy [_First, _Last) to raw _Dest, using _Al
    return _Uninit_copy(_First, _Last, _Dest, _Al, _Ptr_cat(_First, _Dest));
}

template <class _Ty1, class _Ty2, class _Alloc>
_Ty2 *_Uninit_move(_Ty1 *_First, _Ty1 *_Last, _Ty2 *_Dest,
    _Wrap_alloc<_Alloc> &, _Scalar_ptr_iterator_tag)
{   // move [_First, _Last) to raw _Dest, scalar type
    unsigned _Count = (unsigned)(_Last - _First);
    _Ty2 *_Moved = (_Ty2 *)::memmove(&*_Dest, &*_First, _Count * sizeof (*_First)); return _Moved + _Count;
}

template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninitialized_move(_InIt _First, _InIt _Last, _FwdIt _Dest, _Alloc &_Al)
{   // move [_First, _Last) to raw _Dest, using _Al
    return _Uninit_move(_First, _Last, _Dest, _Al, _Ptr_cat(_First, _Dest));
}

template <class _FwdIt>
_FwdIt rotate(_FwdIt _First, _FwdIt _Mid, _FwdIt _Last);

__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char *);

template <class _Ty, class _Alloc> class vector;

template <> class vector<char, allocator<char> > : public _Vector_val<_Simple_types<char> > {
public:
    typedef char _Ty;
    typedef char value_type;
    typedef char *pointer;
    typedef unsigned size_type;
    typedef _Vector_val<_Simple_types<char> > _Myvec;
    typedef _Vector_const_iterator<_Myvec> const_iterator;
    typedef _Wrap_alloc<allocator<char> > _Alty;

    _Alty &_Getal() { return _Alval; }
    size_type size() const { return this->_Mylast - this->_Myfirst; }
    size_type max_size() const { return size_type(-1); }

    template <class _Iter> void _Insert(const_iterator _Where, _Iter _First,
        _Iter _Last, forward_iterator_tag);

    template <class _Iter>
        __forceinline pointer _Ucopy(_Iter _First, _Iter _Last, pointer _Ptr)
    {
        _Alty _Alval(this->_Getal());
        return _Uninitialized_copy(_First, _Last, _Ptr, _Alval);
    }

    template <class _Iter>
        __forceinline pointer _Umove(_Iter _First, _Iter _Last, pointer _Ptr)
    {
        _Alty _Alval(this->_Getal());
        return _Uninitialized_move(_First, _Last, _Ptr, _Alval);
    }

protected:
    size_type _Unused_capacity() const { return this->_Myend - this->_Mylast; }
    size_type _Grow_to(size_type _Count) const;
    void _Xlen() const;

    _Alty _Alval;
};

__declspec(noinline)
vector<char, allocator<char> >::size_type
vector<char, allocator<char> >::_Grow_to(size_type _Count) const
{
    size_type _Capacity = this->_Myend - this->_Myfirst;
    _Capacity = max_size() - _Capacity / 2 < _Capacity ? 0 : _Capacity + _Capacity / 2;
    if (_Capacity < _Count)
        _Capacity = _Count;
    return _Capacity;
}

__declspec(noinline)
void vector<char, allocator<char> >::_Xlen() const
{
    _Xlength_error("vector<T> too long");
}

template <class _Ty>
__declspec(noinline) _Ty *_Allocate(unsigned _Count, _Ty *)
{
    return (_Ty *)::operator new(_Count);
}

template <class _InIt, class _FwdIt, class _Alloc>
__declspec(noinline) _FwdIt _Uninit_copy(_InIt _First, _InIt _Last, _FwdIt _Dest,
    _Wrap_alloc<_Alloc> &, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        *_Dest = *_First;
    return _Dest;
}

template <class _FwdIt>
__declspec(noinline) _FwdIt rotate(_FwdIt _First, _FwdIt _Mid, _FwdIt _Last)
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
void vector<char, allocator<char> >::_Insert(
    const_iterator _Where, _Iter _First, _Iter _Last, forward_iterator_tag)
{
    size_type _Count = _Last - _First;

    if (_Count == 0)
        ;
    else if (_Unused_capacity() < _Count)
        {   // not enough room, reallocate
        if (max_size() - size() < _Count)
            _Xlen();    // result too long

        size_type _Capacity = _Grow_to(size() + _Count);
        pointer _Newvec = _Allocate(_Capacity, (pointer)0);
        pointer _Ptr = _Newvec;

        _Ptr = _Umove(this->_Myfirst, _Where._Ptr, _Newvec);
        _Ptr = _Ucopy(_First, _Last, _Ptr);
        _Umove(_Where._Ptr, this->_Mylast, _Ptr);

        _Count += size();
        if (this->_Myfirst != pointer())
            {   // destroy and deallocate old array
            _Destroy(this->_Myfirst, this->_Mylast);
            this->_Getal().deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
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

} // namespace std

// The exact instantiation p2dpc.obj has: inserting a range of string iterators.
template void std::vector<char, std::allocator<char> >::_Insert<
    std::_String_iterator<std::_String_val<std::_Simple_types<char> > > >(
        std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char> > >,
        std::_String_iterator<std::_String_val<std::_Simple_types<char> > >,
        std::_String_iterator<std::_String_val<std::_Simple_types<char> > >,
        std::forward_iterator_tag);

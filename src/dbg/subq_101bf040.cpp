// @ 0x101bf040 forced frame align pad; conv ??$_Destroy_range@U?$_Wrap_alloc@V?$UTCPoolAllocator@$03V?$vector@KV?$UTCPoolAllocator@$03K@@@std@@@@@std@@@std@@YIXPAV?$vector@KV?$UTCPoolAllocator@$03K@@@0@0AAU?$_Wrap_alloc@V?$UTCPoolAllocator@$03V?$vector@KV?$UTCPoolAllocator@$03K@@@std@@@@@0@U_Nonscalar_ptr_iterator_tag@0@@Z dead=2
// std::vector<std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> >,
//     UTCPoolAllocator<4, std::vector<unsigned long, UTCPoolAllocator<4, unsigned long> > > >::erase
// from dbg.obj.
//
// The original link folded identical COMDATs: the iterator comparisons in this erase carry the
// std::_String_const_iterator<char> names. These minimal declarations give the same mangled
// names, and the tiny bodies stay calls as in the original; nothing here runs.
#include "pool.h"

namespace std {

struct _Iterator_base0 {
    };

template<class _Ty> struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef unsigned int size_type;
    };

template<class _Ty> class _String_val {
public:
    typedef _Ty value_type;
    };

template<class _Myval> class _String_const_iterator : public _Iterator_base0 {
public:
    typedef _String_const_iterator<_Myval> _Myiter;
    typedef typename _Myval::value_type value_type;

    _String_const_iterator(value_type *_Ptrarg = 0) : _Ptr(_Ptrarg) { }

    __declspec(noinline) bool operator==(const _Myiter &) const;
    __declspec(noinline) bool operator!=(const _Myiter &) const;

    value_type *_Ptr;
    };

template<class _Myval>
bool _String_const_iterator<_Myval>::operator==(const _Myiter &_Right) const
    {   // the original link kept one body for the vector and the string iterators
    return (_Ptr == _Right._Ptr);
    }

template<class _Myval>
bool _String_const_iterator<_Myval>::operator!=(const _Myiter &_Right) const
    {   // the original link kept one body for the vector and the string iterators
    return (!(*this == _Right));
    }

template<class _Val_types> class _Vector_val {
public:
    typedef _Vector_val<_Val_types> _Myt;
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::pointer pointer;

    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    };

template<class _Myvec> class _Vector_const_iterator : public _Iterator_base0 {
public:
    typedef _Vector_const_iterator<_Myvec> _Myiter;
    typedef typename _Myvec::pointer pointer;

    _Vector_const_iterator() : _Ptr(0) { }
    _Vector_const_iterator(pointer _Parg) : _Ptr(_Parg) { }

    __forceinline bool operator==(const _Myiter &_Right) const
        {   // folded with _Folded::operator== in the original link
        return ((const _Folded &)*this == (const _Folded &)_Right);
        }

    __forceinline bool operator!=(const _Myiter &_Right) const
        {   // folded with _Folded::operator!= in the original link
        return ((const _Folded &)*this != (const _Folded &)_Right);
        }

    typedef _String_const_iterator<_String_val<_Simple_types<char> > > _Folded;

    pointer _Ptr;
    };

template<class _Myvec> class _Vector_iterator : public _Vector_const_iterator<_Myvec> {
public:
    typedef _Vector_iterator<_Myvec> _Myiter;
    typedef _Vector_const_iterator<_Myvec> _Mybase;
    typedef typename _Myvec::pointer pointer;

    _Vector_iterator() { }
    _Vector_iterator(pointer _Parg) : _Mybase(_Parg) { }
    };

struct _Nonscalar_ptr_iterator_tag {
    };

template<class _InIt, class _OutIt>
_OutIt _Move(_InIt, _InIt, _OutIt, _Nonscalar_ptr_iterator_tag);

template<class _InIt, class _OutIt>
_OutIt _Move(_InIt _First, _InIt _Last, _OutIt _Dest)
    {   // the tag is an uninitialized local, so no store is made for it
    _Nonscalar_ptr_iterator_tag _Cat;
    return (_Move(_First, _Last, _Dest, _Cat));
    }

template<class _InIt, class _OutIt>
__declspec(noinline) _OutIt _Move(_InIt _First, _InIt _Last, _OutIt _Dest,
    _Nonscalar_ptr_iterator_tag)
    {   // move [_First, _Last) to [_Dest, ...), arbitrary type
    for (; _First != _Last; ++_Dest, ++_First)
        *_Dest = *_First;
    return (_Dest);
    }

template<class _Alloc> struct _Wrap_alloc : _Alloc {
    typedef _Alloc _Mybase;

    _Wrap_alloc() { }
    _Wrap_alloc(const _Alloc &_Right) : _Mybase(_Right) { }
    };

template<class _Alloc>
void _Destroy_range(typename _Alloc::pointer _First,
    typename _Alloc::pointer _Last, _Alloc &_Al, _Nonscalar_ptr_iterator_tag);

template<class _Alloc>
__declspec(noinline) void _Destroy_range(typename _Alloc::pointer _First,
    typename _Alloc::pointer _Last, _Alloc &_Al, _Nonscalar_ptr_iterator_tag)
    {   // destroy [_First, _Last), arbitrary type
    for (; _First != _Last; ++_First)
        _Al.destroy(_First);
    }

template<class _Ty, class _Alloc> class vector {
public:
    typedef _Vector_val<_Simple_types<_Ty> > _Myt;
    typedef _Vector_iterator<_Myt> iterator;
    typedef _Vector_const_iterator<_Myt> const_iterator;
    typedef _Ty *pointer;
    typedef _Alloc allocator_type;
    typedef _Wrap_alloc<_Alloc> _Alty;

    iterator begin()
        { return (iterator(_Myfirst)); }

    iterator end()
        { return (iterator(_Mylast)); }

    iterator _Make_iter(const_iterator _Where)
        { return (iterator(_Where._Ptr)); }

    _Alty &_Getal()
        {   // the allocator is empty, so its address does not matter
        return (*(_Alty *)this);
        }

    void _Destroy(pointer _First, pointer _Last)
        {   // destroy [_First, _Last) using allocator
        _Nonscalar_ptr_iterator_tag _Cat;
        _Destroy_range(_First, _Last, this->_Getal(), _Cat);
        }

    void clear();

    iterator erase(const_iterator _First_arg, const_iterator _Last_arg);

    ~vector();

    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    };

typedef vector<unsigned long, UTCPoolAllocator<4, unsigned long> > VK4;
typedef vector<VK4, UTCPoolAllocator<4, VK4> > VVK4;

template<>
__declspec(noinline) void VVK4::clear()
    {
    _Mylast = _Myfirst;
    }

template<>
VVK4::iterator VVK4::erase(VVK4::const_iterator _First_arg, VVK4::const_iterator _Last_arg)
    {   // erase [_First, _Last)
    if (_First_arg == begin() && _Last_arg == end())
        clear();
    else if (_First_arg != _Last_arg)
        {   // clear partial
        iterator _First = _Make_iter(_First_arg);
        iterator _Last = _Make_iter(_Last_arg);

        if (_First != _Last)
            {   // worth doing, copy down over hole
            pointer _Ptr = _Move(_Last._Ptr, this->_Mylast, _First._Ptr);
            this->_Destroy(_Ptr, this->_Mylast);
            this->_Mylast = _Ptr;
            }
        }
    return (_Make_iter(_First_arg));
    }

} // namespace std

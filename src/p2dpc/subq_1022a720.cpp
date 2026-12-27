// build: ltcg
// @ 0x1022a720 exact
// std::vector<std::_Tgt_state_t<const char *>::_Grp_t,
//     std::allocator<std::_Tgt_state_t<const char *>::_Grp_t> >::operator= from p2dpc.obj.
//
// The original was built with STL headers that call _Container_base0::_Orphan_all
// through its DLL import, and that keep empty(), clear(), _Move, _Uninit_copy and _Buy
// out of line; these headers define them inline, so everything is hand-declared here and
// the calls re-created (the same convention as subq_10229090.cpp).
#include "pool.h"
#include "imports.h"

// The DLL imports operator delete through its IAT entry.
__forceinline void __cdecl operator delete(void *p) throw() { imported_delete(p); }

namespace std {

template <class _BidIt> class _Tgt_state_t {
public:
    struct _Grp_t {
        _BidIt _Begin;
        _BidIt _End;
    };
};

typedef _Tgt_state_t<const char *>::_Grp_t Grp;

// Same name and no layout, as in the original headers: _Orphan_all is imported.
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

template <class _Alloc> struct _Wrap_alloc;

template <class _Ty> class allocator;

struct _Nonscalar_ptr_iterator_tag {};

template <class _Ty1, class _Ty2>
_Nonscalar_ptr_iterator_tag _Ptr_cat(_Ty1 *, _Ty2 *)
{   // the tag is an uninitialized local, so no store is made for it
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

template <class _InIt, class _OutIt>
_OutIt _Move(_InIt, _InIt, _OutIt, _Nonscalar_ptr_iterator_tag);

template <class _InIt, class _FwdIt, class _Alloc>
_FwdIt _Uninit_copy(_InIt, _InIt, _FwdIt, _Wrap_alloc<_Alloc> &,
    _Nonscalar_ptr_iterator_tag);

// The empty allocator wrapper; the allocator itself never matters here.
template <class _Alloc> struct _Wrap_alloc {
    typedef Grp value_type;
    typedef Grp *pointer;

    pointer allocate(size_t _Count)
        { return ((pointer)::operator new(_Count * sizeof(Grp))); }
    void deallocate(pointer _Ptr, size_t)
        { ::operator delete(_Ptr); }
    void construct(pointer _Ptr, const Grp &_Val)
        { new ((void *)_Ptr) Grp(_Val); }
};

template <class _Ty, class _Alloc> class vector;

// The clear the original link kept for every vector COMDAT.
template <> class vector<unsigned char, UTCPoolAllocator<8, unsigned char> > {
public:
    __declspec(noinline) void clear()
        { _Mylast = _Myfirst; }

    unsigned char *_Myfirst;
    unsigned char *_Mylast;
    unsigned char *_Myend;
};

typedef vector<unsigned char, UTCPoolAllocator<8, unsigned char> > Vuc8;

template <> class vector<Grp, allocator<Grp> > : public _Container_base0 {
public:
    typedef Grp _Ty;
    typedef allocator<Grp> _Alloc;
    typedef _Wrap_alloc<_Alloc> _Alty;
    typedef _Ty *pointer;
    typedef unsigned int size_type;

    _Alty &_Getal() { return _Alval; }
    size_type size() const { return _Mylast - _Myfirst; }
    size_type capacity() const { return _Myend - _Myfirst; }
    bool empty() const;
protected:
    bool _Buy(size_type _Count);
public:
    vector &operator=(const vector &_Right);

    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    _Alty _Alval;
};

__declspec(noinline) bool vector<Grp, allocator<Grp> >::empty() const
{
    return _Myfirst == _Mylast;
}

__declspec(noinline) bool vector<Grp, allocator<Grp> >::_Buy(size_type _Count)
{
    _Myfirst = _Mylast = _Myend = 0;
    if (_Count == 0)
        return false;
    _Myfirst = _Alval.allocate(_Count);
    _Mylast = _Myfirst;
    _Myend = _Myfirst + _Count;
    return true;
}

// The nonscalar move loop; the original link kept _Move<_Loop_vals_t *> as its name.
template <>
__declspec(noinline)
Grp *_Move<Grp *, Grp *>(Grp *_First, Grp *_Last, Grp *_Dest,
    _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        *_Dest = *_First;
    return _Dest;
}

template <>
__declspec(noinline)
Grp *_Uninit_copy(Grp *_First, Grp *_Last, Grp *_Dest,
    _Wrap_alloc<allocator<Grp> > &_Al, _Nonscalar_ptr_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        _Al.construct(_Dest, *_First);
    return _Dest;
}

// The body is the vector header's operator=.
vector<Grp, allocator<Grp> > &
vector<Grp, allocator<Grp> >::operator=(const vector &_Right)
{
    if (this != &_Right)
    {
        _Orphan_all();
        if (_Right.empty())
            ((Vuc8 *)this)->clear();
        else if (_Right.size() <= size())
        {
            pointer _Ptr = _Move(_Right._Myfirst, _Right._Mylast, _Myfirst,
                _Ptr_cat(_Right._Myfirst, _Myfirst));
            _Mylast = _Myfirst + _Right.size();
        }
        else if (_Right.size() <= capacity())
        {
            pointer _Ptr = _Right._Myfirst + size();
            _Move(_Right._Myfirst, _Ptr, _Myfirst,
                _Ptr_cat(_Right._Myfirst, _Myfirst));
            _Mylast = _Uninit_copy(_Ptr, _Right._Mylast, _Mylast,
                _Getal(), _Ptr_cat(_Ptr, _Mylast));
        }
        else
        {
            if (_Myfirst != pointer())
                _Getal().deallocate(_Myfirst, _Myend - _Myfirst);
            if (_Buy(_Right.size()))
                _Mylast = _Uninit_copy(_Right._Myfirst, _Right._Mylast,
                    _Myfirst, _Getal(), _Ptr_cat(_Right._Myfirst, _Myfirst));
        }
    }
    return *this;
}

}

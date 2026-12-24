// build: ltcg
// @ 0x10239c40 forced 0,1,2,3,4,5,6,7,8,9,10,11,12; conv ??$_Uninit_move@III@std@@YIPAIPAI00AAU?$_Wrap_alloc@V?$allocator@I@std@@@0@0U_Scalar_ptr_iterator_tag@0@@Z dead=3,4; conv ?_Xlen@?$vector@DV?$allocator@D@std@@@std@@IBEXXZ dead=0; conv ??$_Allocate@I@std@@YIPAIIPAI@Z dead=1; conv ?_Ufill@?$vector@IV?$allocator@_N@std@@@std@@IAEPAIPAIIPBI@Z dead=0
// std::vector<unsigned int, std::allocator<bool> >::_Insert_n - the word vector
// inside std::vector<bool>. Hand-declared: the original's <vector> is an older
// revision than the VC11 headers (it calls _Uninit_move, not _Umove), so the std
// pieces are declared here with the library's mangled names.
#pragma warning(disable: 4483)

namespace std {

class _Container_base0 {
public:
    __declspec(dllimport) void _Orphan_all();
};

template<class _Ty> class allocator;

template<class _Ty>
struct _Simple_types {
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef const _Ty *const_pointer;
    typedef _Ty &reference;
    typedef const _Ty &const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
};

template<class _Val_types>
class _Vector_val : public _Container_base0 {
public:
    typedef typename _Val_types::value_type value_type;
    typedef typename _Val_types::pointer pointer;
    typedef typename _Val_types::const_pointer const_pointer;
    typedef typename _Val_types::reference reference;
    typedef typename _Val_types::const_reference const_reference;
    typedef typename _Val_types::size_type size_type;
    typedef typename _Val_types::difference_type difference_type;
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
};

template<class _Myvec>
class _Vector_const_iterator {
public:
    typedef typename _Myvec::pointer pointer;
    typedef typename _Myvec::difference_type difference_type;
    _Vector_const_iterator() : _Ptr(0) {}
    _Vector_const_iterator(pointer _Parg, const void *) : _Ptr(_Parg) {}
    pointer _Ptr;
};

template<class _Myvec>
class _Vector_iterator : public _Vector_const_iterator<_Myvec> {
public:
    typedef _Vector_iterator<_Myvec> _Myiter;
    typedef _Vector_const_iterator<_Myvec> _Mybase;
    _Vector_iterator() {}
    _Vector_iterator(typename _Myvec::pointer _Parg, const void *_Pvector)
        : _Mybase(_Parg, _Pvector) {}
    _Myiter operator+(typename _Myvec::difference_type _Off) const
    {
        _Myiter _Tmp = *this;
        _Tmp._Ptr += _Off;
        return _Tmp;
    }
};

struct _Scalar_ptr_iterator_tag {};

// The library's tag function: the tag it returns is never initialised.
template<class _Ty1, class _Ty2>
inline _Scalar_ptr_iterator_tag _Ptr_cat(_Ty1 *, _Ty2 *)
{
    _Scalar_ptr_iterator_tag _Cat;
    return (_Cat);
}

template<class _Alloc>
struct _Wrap_alloc : public _Alloc {
    typedef _Alloc _Mybase;
};

template<class _Ty>
class allocator {
public:
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef unsigned int size_type;
};

// The vector whose _Insert_n this is; other instantiations only supply the
// ICF-folded _Xlen / _Grow_to call targets the original shows.
template<class _Ty, class _Alloc>
class vector : public _Vector_val<_Simple_types<_Ty> > {
public:
    typedef _Vector_val<_Simple_types<_Ty> > _Mybase;
    typedef _Ty value_type;
    typedef _Ty *pointer;
    typedef unsigned int size_type;
    typedef _Vector_iterator<_Mybase> iterator;
    typedef _Vector_const_iterator<_Mybase> const_iterator;
    typedef _Wrap_alloc<_Alloc> _Alty;

    iterator begin() { return iterator(this->_Myfirst, this); }
    size_type size() const { return (this->_Mylast - this->_Myfirst); }
    size_type max_size() const { return (0x3fffffff); }
    size_type _Unused_capacity() const { return (this->_Myend - this->_Mylast); }

protected:
    __declspec(noreturn) void _Xlen() const;
    size_type _Grow_to(size_type) const;
    pointer _Ufill(pointer, size_type, const value_type *);
    iterator _Insert_n(const_iterator, size_type, const value_type &);
    _Wrap_alloc<allocator<_Ty> > &_Moveal() { return (_Wrap_alloc<allocator<_Ty> > &)_Alval; }

    template<class _Ty2, class _Alloc2> friend class vector;

private:
    _Alty _Alval;
};

template<class _Ty>
_Ty *_Allocate(unsigned int, _Ty *);

// The call targets are the allocator<unsigned int> instantiation, with which the allocator<bool> one was folded.
template<class _Ty, class _Ty2, class _Tgt>
_Tgt *_Uninit_move(_Ty *, _Ty *, _Tgt *,
    _Wrap_alloc<allocator<_Tgt> > &, _Ty2 *, _Scalar_ptr_iterator_tag);

template<class _FwdIt, class _Ty>
void _Fill(_FwdIt, _FwdIt, const _Ty &);

template<class _BidIt1, class _BidIt2>
_BidIt1 _Copy_backward(_BidIt1, _BidIt1, _BidIt2, _Scalar_ptr_iterator_tag);

} // namespace std

extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);

std::_Vector_iterator<std::_Vector_val<std::_Simple_types<unsigned int> > >
std::vector<unsigned int, std::allocator<bool> >::_Insert_n(
    const_iterator _Where, size_type _Count, const value_type &_Val)
{
    size_type _Off = _Where._Ptr - this->_Myfirst;
    if (_Count == 0)
        ;
    else if (_Unused_capacity() < _Count)
    {	// not enough room, reallocate
        if (max_size() - size() < _Count)
            ((const vector<char, allocator<char> > *)this)->_Xlen();

        size_type _Capacity = ((const vector<unsigned long, allocator<unsigned long> > *)this)
            ->_Grow_to(size() + _Count);
        pointer _Newvec = _Allocate<unsigned int>(_Capacity, 0);
        size_type _Whereoff = _Where._Ptr - this->_Myfirst;

        _Ufill(_Newvec + _Whereoff, _Count, &_Val);

        _Uninit_move<unsigned int, unsigned int, unsigned int>(
            this->_Myfirst, _Where._Ptr, _Newvec, _Moveal(), (unsigned int *)0, _Ptr_cat(this->_Myfirst, _Newvec));
        _Uninit_move<unsigned int, unsigned int, unsigned int>(
            _Where._Ptr, this->_Mylast, _Newvec + (_Whereoff + _Count),
            _Moveal(), (unsigned int *)0, _Ptr_cat(_Where._Ptr, _Newvec + (_Whereoff + _Count)));

        _Count += size();
        if (this->_Myfirst != pointer())
            __identifier("??3@YAXPAX@Z")(this->_Myfirst);

        this->_Orphan_all();
        this->_Myend = _Newvec + _Capacity;
        this->_Mylast = _Newvec + _Count;
        this->_Myfirst = _Newvec;
    }
    else if ((size_type)(this->_Mylast - _Where._Ptr) < _Count)
    {	// new stuff spills off end
        value_type _Tmp = _Val;	// in case _Val is in sequence

        _Uninit_move<unsigned int, unsigned int, unsigned int>(
            _Where._Ptr, this->_Mylast, _Where._Ptr + _Count,
            _Moveal(), (unsigned int *)0, _Ptr_cat(_Where._Ptr, _Where._Ptr + _Count));

        _Ufill(this->_Mylast,
            _Count - (this->_Mylast - _Where._Ptr), &_Tmp);

        this->_Mylast += _Count;
        _Fill(_Where._Ptr, this->_Mylast - _Count, _Tmp);
    }
    else
    {	// new stuff can all be assigned
        value_type _Tmp = _Val;	// in case _Val is in sequence

        pointer _Oldend = this->_Mylast;
        this->_Mylast = _Uninit_move<unsigned int, unsigned int, unsigned int>(
            _Oldend - _Count, _Oldend, this->_Mylast,
            _Moveal(), (unsigned int *)0, _Ptr_cat(_Oldend - _Count, this->_Mylast));

        _Copy_backward(_Where._Ptr, _Oldend - _Count, _Oldend,
            _Ptr_cat(_Where._Ptr, _Oldend));
        _Fill(_Where._Ptr, _Where._Ptr + _Count, _Tmp);
    }

    return begin() + _Off;
}

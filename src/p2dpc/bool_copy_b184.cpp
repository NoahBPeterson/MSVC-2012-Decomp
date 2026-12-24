// std::_Copy_impl and std::_Copy_backward for vector<bool> iterators, from
// p2dpc.obj. The library classes are declared here with only the members the
// loops use: the original calls the comparison and the steps out of line, and
// cl puts them inline when it sees the bodies of <vector>.
namespace std {

template<class _Ty> class allocator;
template<class _Alloc> struct _Wrap_alloc;
struct _Nonscalar_ptr_iterator_tag {};

template<class _Alvbase> class _Vb_iter_base {
public:
    const unsigned int *_Myptr;
    unsigned int _Myoff;
};

template<class _Alvbase> class _Vb_reference : public _Vb_iter_base<_Alvbase> {
public:
    __forceinline _Vb_reference(const _Vb_iter_base<_Alvbase>& _Right)
    {
        this->_Myptr = _Right._Myptr;
        this->_Myoff = _Right._Myoff;
    }
    _Vb_reference& operator=(const _Vb_reference& _Right);
};

template<class _Alvbase> class _Vb_const_iterator : public _Vb_iter_base<_Alvbase> {
public:
    bool operator!=(const _Vb_const_iterator& _Right) const;
    void _Dec();
    void _Inc();
};

template<class _Alvbase> class _Vb_iterator : public _Vb_const_iterator<_Alvbase> {
public:
    __forceinline _Vb_reference<_Alvbase> operator*() const { return _Vb_reference<_Alvbase>(*this); }
    __forceinline _Vb_iterator& operator++() { this->_Inc(); return *this; }
    __forceinline _Vb_iterator& operator--() { this->_Dec(); return *this; }
};

template<class _InIt, class _OutIt>
_OutIt _Copy_impl(_InIt _First, _InIt _Last, _OutIt _Dest, _Nonscalar_ptr_iterator_tag)
{
    for (;; ++_Dest, ++_First) {
        if (!(_First != _Last))
            return _Dest;
        *_Dest = *_First;
    }
}

template<class _BidIt1, class _BidIt2>
_BidIt2 _Copy_backward(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest, _Nonscalar_ptr_iterator_tag)
{
    for (;;) {
        if (!(_First != _Last))
            return _Dest;
        *--_Dest = *--_Last;
    }
}

}

typedef std::_Vb_iterator<std::_Wrap_alloc<std::allocator<unsigned int> > > VbIt;

// @ 0x102285e0 open 91% other: every argument sits 4 bytes higher in the original, whose link put the unread empty tag in the first stack slot; ours is last with /GL too, whatever members, constructors or destructor the tag has. The test also stands at the top of the loop there, ours at the bottom
template VbIt std::_Copy_impl<VbIt, VbIt>(VbIt, VbIt, VbIt, std::_Nonscalar_ptr_iterator_tag);
// @ 0x10228540 open 97% other: every argument sits 4 bytes higher in the original, whose link put the unread empty tag in the first stack slot, ours is last. The test also stands at the top of the loop there, ours at the bottom
template VbIt std::_Copy_backward<VbIt, VbIt>(VbIt, VbIt, VbIt, std::_Nonscalar_ptr_iterator_tag);

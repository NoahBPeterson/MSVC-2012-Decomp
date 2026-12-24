// build: ltcg
// @ 0x10238430 exact
// std::basic_string<char>::_Assign_rv(basic_string &&) from p2dpc.obj.
// The std pieces are declared by hand so the calls keep the original's
// ICF-folded names: char_traits<char>::move, allocator<unsigned int>::construct
// and basic_string<char>::_Tidy.

namespace std {

template<class _Elem> struct char_traits {
    static _Elem *__cdecl move(_Elem *, const _Elem *, unsigned);
};

template<class _Ty> class allocator {
public:
    typedef _Ty value_type;
    void construct(_Ty *, const _Ty &);
};

template<class _Elem, class _Traits, class _Alloc> class basic_string {
public:
    typedef basic_string<_Elem, _Traits, _Alloc> _Myt;
    typedef _Alloc allocator_type;
    typedef unsigned size_type;
    enum { _BUF_SIZE = 16 };

    void _Assign_rv(_Myt &&);
    void _Tidy(bool = false, size_type = 0);  // public in the folded copy the original calls
    _Alloc &_Getal() const { return *(_Alloc *)this; }

private:
    union _Bxty {
        _Elem _Buf[_BUF_SIZE];
        _Elem *_Ptr;
    };
    _Bxty _Bx;                                  // 0x00
    size_type _Mysize;                          // 0x10
    size_type _Myres;                           // 0x14
};

} // namespace std

extern "C" void *__cdecl memmove(void *, const void *, unsigned);

// Kept a call; the LTCG link passes its first two arguments in registers.
__declspec(noinline) char *__cdecl std::char_traits<char>::move(
    char *_First1, const char *_First2, unsigned _Count)
{
    return (char *)memmove(_First1, _First2, _Count);
}

// assign by moving _Right: steal its buffer, or copy a short one (xstring _Assign_rv)
void std::basic_string<char, std::char_traits<char>, std::allocator<char> >::_Assign_rv(
    std::basic_string<char, std::char_traits<char>, std::allocator<char> > &&_Right)
{
    if (_Right._Myres < this->_BUF_SIZE)
        _Traits::move(this->_Bx._Buf, _Right._Bx._Buf, _Right._Mysize + 1);
    else {
        // the char allocator is empty and shares the string's address; the
        // original call is the folded allocator<unsigned int>::construct
        ((std::allocator<unsigned int> &)_Getal()).construct(
            (unsigned int *)&this->_Bx._Ptr, (const unsigned int &)_Right._Bx._Ptr);
        _Right._Bx._Ptr = 0;
    }
    this->_Mysize = _Right._Mysize;
    this->_Myres = _Right._Myres;
    _Right._Tidy();
}

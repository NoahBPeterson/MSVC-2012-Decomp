// @ 0x1023b860 exact
// build: ltcg
// Library template member from p2dpc.obj: std::basic_stringbuf<char>::pbackfail.
// The original build imported basic_streambuf's members from the STL DLL and kept
// char_traits' eq out of line, so the std pieces are declared by hand with the
// shipped headers' names and layout. No standard header is included.

// TupleType::EquivType has the same body as char_traits<char>::eq_int_type; the
// link kept its name, so the call is routed through it.
class TupleType {
public:
    unsigned bits;
    // The real body (fgopt/equivtype.cpp): the link knows that it leaves its arguments as they are.
    static __declspec(noinline) bool EquivType(const TupleType &a, const TupleType &b) { return a.bits == b.bits; }
};

// Only the name of the pool allocator is needed, as a template argument.
template <int Pool, class T>
class UTCPoolAllocator;

namespace std {
    template <class _Elem>
    struct char_traits;

    template <>
    struct char_traits<char> {
        typedef char char_type;
        typedef int int_type;

        static __declspec(noinline) bool __cdecl eq(const char_type &_Left,
            const char_type &_Right) { return (_Left == _Right); }
        static char_type __cdecl to_char_type(const int_type &_Meta)
            { return ((char_type)_Meta); }
        static bool __cdecl eq_int_type(const int_type &_Left,
            const int_type &_Right)
            { return (TupleType::EquivType(*(const TupleType *)&_Left, *(const TupleType *)&_Right)); }
        static int_type __cdecl not_eof(const int_type &_Meta)
            { return (_Meta != eof() ? _Meta : (int_type)!eof()); }
        static int_type __cdecl eof() { return ((int_type)-1); }
    };

    template <class _Elem, class _Traits>
    class basic_streambuf {
    public:
        virtual ~basic_streambuf() {}
    protected:
        // The library defines these in the class. The original did not expand them, so each one is
        // a call through its import slot; with a body c2 does not keep the slot's address in a register.
        __declspec(dllimport) __declspec(noinline) _Elem *eback() const { return *_IGfirst; }
        __declspec(dllimport) __declspec(noinline) _Elem *gptr() const { return *_IGnext; }
        __declspec(dllimport) __declspec(noinline) void gbump(int _Off) { *_IGcount -= _Off; *_IGnext += _Off; }
    private:
        _Elem *_Gfirst;     // beginning of read buffer
        _Elem *_Pfirst;     // beginning of write buffer
        _Elem **_IGfirst;   // pointer to beginning of read buffer
        _Elem **_IPfirst;   // pointer to beginning of write buffer
        _Elem *_Gnext;      // current position in read buffer
        _Elem *_Pnext;      // current position in write buffer
        _Elem **_IGnext;    // pointer to current position in read buffer
        _Elem **_IPnext;    // pointer to current position in write buffer
        int _Gcount;        // length of read buffer
        int _Pcount;        // length of write buffer
        int *_IGcount;      // pointer to length of read buffer
        int *_IPcount;      // pointer to length of write buffer
    protected:
        void *_Plocale;     // pointer to imbued locale object
    };

    template <class _Elem, class _Traits, class _Alloc>
    class basic_stringbuf : public basic_streambuf<_Elem, _Traits> {
    public:
        typedef basic_streambuf<_Elem, _Traits> _Mysb;
        typedef typename _Traits::int_type int_type;

        enum _Strstate {
            _Noread = 1,    // conversion not necessary
            _Constant = 2,  // array is constant
            _Append = 4,    // characters at end
            _Atend = 8      // position is at end
        };

    protected:
        virtual int_type pbackfail(int_type _Meta = _Traits::eof());

        _Elem *_Seekhigh;   // 0x38
        int _Mystate;       // 0x3c
    };

    template <class _Elem, class _Traits, class _Alloc>
    typename _Traits::int_type basic_stringbuf<_Elem, _Traits, _Alloc>::
        pbackfail(typename _Traits::int_type _Meta)
    {   // put an element back to stream
        if (_Mysb::gptr() == 0
            || _Mysb::gptr() <= _Mysb::eback()
            || !_Traits::eq_int_type(_Traits::eof(), _Meta)
            && !_Traits::eq(_Traits::to_char_type(_Meta), _Mysb::gptr()[-1])
            && _Mystate & _Constant)
            return (_Traits::eof());    // can't put back, fail
        else
            {   // back up one position and store put-back character
            _Mysb::gbump(-1);
            if (!_Traits::eq_int_type(_Traits::eof(), _Meta))
                *_Mysb::gptr() = _Traits::to_char_type(_Meta);
            return (_Traits::not_eof(_Meta));
            }
    }
}

template class std::basic_stringbuf<char,
    std::char_traits<char>, UTCPoolAllocator<8, char> >;

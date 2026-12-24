// build: ltcg /GS /EHs-c-
// @ 0x10229490 forced frame align pad; conv ?_Getcoll@?$_Regex_traits@D@std@@QBEPBV?$collate@D@2@XZ align
// std::_Regex_traits<char>::transform_primary<char *> and <const char *> from
// p2dpc.obj (ICF-merged in the original).  The body is the plain STL header
// one: every library call stays out of line, only the vector accessors fold.
namespace std {

template<class _Elem> struct char_traits;
template<class _Ty> class allocator;

template<class _Elem, class _Traits, class _Ax> class basic_string {
public:
    basic_string();
    __forceinline ~basic_string() { _Tidy(true, 0); }
    basic_string& operator=(basic_string&&);
    void _Tidy(bool _Built, unsigned int _Newsize);

private:
    union {
        char _Buf[16];
        _Elem *_Ptr;
    } _Bx;
    unsigned int _Mysize;
    unsigned int _Myres;
};

template<class _Elem, class _Ax> class vector {
public:
    template<class _Iter>
    vector(_Iter _First, _Iter _Last, void **_P = 0);

    __forceinline ~vector() { _Tidy(); }

protected:
    void _Tidy();

public:
    __forceinline _Elem *begin() { return _Myfirst; }
    __forceinline unsigned int size() const
    {
        return (unsigned int)(_Mylast - _Myfirst);
    }

    _Elem *_Myfirst;
    _Elem *_Mylast;
    _Elem *_Myend;
};

template<class _Elem> class ctype {
public:
    __declspec(dllimport) const _Elem *tolower(_Elem *, const _Elem *) const;
};

template<class _Elem> class collate {
public:
    basic_string<_Elem, char_traits<_Elem>, allocator<_Elem> >
        transform(const _Elem *, const _Elem *) const;
};

template<class _Elem> class _Regex_traits {
public:
    template<class _FwdIt>
    basic_string<_Elem, char_traits<_Elem>, allocator<_Elem> >
        transform_primary(_FwdIt _First, _FwdIt _Last) const
    {
        basic_string<_Elem, char_traits<_Elem>, allocator<_Elem> > _Res;

        if (_First != _Last)
            {
            vector<_Elem, allocator<_Elem> > _Temp(_First, _Last);

            _Getctype()->tolower(&*_Temp.begin(),
                &*_Temp.begin() + _Temp.size());
            _Res = _Getcoll()->transform(&*_Temp.begin(),
                &*_Temp.begin() + _Temp.size());
            }
        return (_Res);
    }

    const ctype<_Elem> *_Getctype() const;
    const collate<_Elem> *_Getcoll() const;
};

template<class _Elem, class _Ax>
template<class _Iter>
vector<_Elem, _Ax>::vector(_Iter _First, _Iter _Last, void **)
{
    _Elem *_P = new _Elem[64];
    _Myfirst = _P;
    // Copied from the end: a callee that reads through a changing _Last is what
    // makes the link give the caller a /GS copy of that argument.
    _P += _Last - _First;
    for (_Elem *_Q = _P; _First != _Last;)
        *--_Q = *--_Last;
    _Mylast = _Myend = _P;
}

}

#pragma inline_depth(0)
template std::basic_string<char, std::char_traits<char>, std::allocator<char> >
std::_Regex_traits<char>::transform_primary<char *>(char *, char *) const;
template std::basic_string<char, std::char_traits<char>, std::allocator<char> >
std::_Regex_traits<char>::transform_primary<const char *>(const char *,
    const char *) const;

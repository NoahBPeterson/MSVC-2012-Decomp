// build: ltcg /EHs-c-
// @ 0x10226560 forced frame align on
// std::operator<<(basic_ostream<char>&, const char*) from <ostream>. The original
// keeps every DLL member as an IAT call, so the std types are declared by hand
// with only the two tiny bodies the original inlined (eof, ~sentry) and that of width().
namespace std {
typedef __int64 streamsize;

template<class _Elem> struct char_traits;
template<class _Elem, class _Traits> class basic_streambuf;
template<class _Elem, class _Traits> class basic_ios;
template<class _Elem, class _Traits> class basic_ostream;

class ios_base {
public:
    typedef int iostate;
    typedef int fmtflags;
    enum { goodbit = 0, badbit = 4, adjustfield = 0x1c0, left = 0x40 };

    // An inline member of the imported class that the original did not expand:
    // with the body known, the address of its import is read at each call.
    __declspec(dllimport) __declspec(noinline) streamsize width() const { return _Wide; }
    streamsize _Wide;
    __declspec(dllimport) streamsize width(streamsize _Newwidth);
    __declspec(dllimport) fmtflags flags() const;
};

template<> struct char_traits<char> {
public:
    typedef int int_type;
    static unsigned int __cdecl length(const char *_First);
    static bool __cdecl eq_int_type(const int_type &_Left, const int_type &_Right);
    static int_type eof() { return (-1); }
};

__declspec(noinline) unsigned int __cdecl char_traits<char>::length(const char *_First)
{
    const char *_Last = _First;
    while (*_Last)
        ++_Last;
    return (unsigned int)(_Last - _First);
}

__declspec(noinline) bool __cdecl char_traits<char>::eq_int_type(
    const int_type &_Left, const int_type &_Right)
{
    return (_Left == _Right);
}

template<class _Elem, class _Traits> class basic_streambuf {
public:
    __declspec(dllimport) int sputc(char _Ch);
    __declspec(dllimport) streamsize sputn(const char *, streamsize);
};

template<class _Elem, class _Traits> class basic_ios : public ios_base {
public:
    __declspec(dllimport) _Elem fill() const;
    __declspec(dllimport) basic_streambuf<_Elem, _Traits> *rdbuf() const;
    __declspec(dllimport) void setstate(iostate _State, bool _Reraise = false);
};

template<class _Elem, class _Traits>
class basic_ostream : virtual public basic_ios<_Elem, _Traits> {
public:
    typedef basic_ostream<_Elem, _Traits> _Myt;

    __declspec(dllimport) void _Osfx();

    class _Sentry_base {
    public:
        _Sentry_base(_Myt &_Ostr);
        ~_Sentry_base();
        _Myt &_Myostr;
    };

    class sentry : public _Sentry_base {
    public:
        explicit sentry(_Myt &_Ostr);
        ~sentry() { this->_Myostr._Osfx(); }
        operator bool() const { return _Ok; }

    private:
        bool _Ok;
    };
};

template<class _Traits>
basic_ostream<char, _Traits> &operator<<(basic_ostream<char, _Traits> &_Ostr, const char *_Val)
{   // insert NTBS into char stream
    typedef char _Elem;
    typedef basic_ostream<_Elem, _Traits> _Myos;
    ios_base::iostate _State = ios_base::goodbit;
    streamsize _Count = (streamsize)_Traits::length(_Val);   // may overflow
    streamsize _Pad = _Ostr.width() <= 0 || _Ostr.width() <= _Count
        ? 0 : _Ostr.width() - _Count;
    const typename _Myos::sentry _Ok(_Ostr);

    if (!_Ok)
        _State |= ios_base::badbit;
    else
        {   // state okay, insert
        if ((_Ostr.flags() & ios_base::adjustfield) != ios_base::left)
            for (; 0 < _Pad; --_Pad)   // pad on left
                if (_Traits::eq_int_type(_Traits::eof(),
                    _Ostr.rdbuf()->sputc(_Ostr.fill())))
                    {   // insertion failed, quit
                    _State |= ios_base::badbit;
                    break;
                    }

        if (_State == ios_base::goodbit
            && _Ostr.rdbuf()->sputn(_Val, _Count) != _Count)
            _State |= ios_base::badbit;

        if (_State == ios_base::goodbit)
            for (; 0 < _Pad; --_Pad)   // pad on right
                if (_Traits::eq_int_type(_Traits::eof(),
                    _Ostr.rdbuf()->sputc(_Ostr.fill())))
                    {   // insertion failed, quit
                    _State |= ios_base::badbit;
                    break;
                    }
        _Ostr.width(0);
        }

    _Ostr.setstate(_State);
    return (_Ostr);
}

template basic_ostream<char, char_traits<char> >& operator<<(
    basic_ostream<char, char_traits<char> >&, const char *);

}  // namespace std

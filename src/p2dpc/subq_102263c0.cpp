// build: ltcg /EHs-c-
// @ 0x102263c0 forced recalc t79 on; reg t204 ebx
// std::operator<<(basic_ostream<char>&, char) from <ostream>. The original
// keeps every DLL member as an IAT call, so the std types are declared by hand
// with only the tiny bodies the original inlined (eof, ~sentry operator bool).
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

    __declspec(dllimport) streamsize width() const;
    __declspec(dllimport) streamsize width(streamsize _Newwidth);
    __declspec(dllimport) fmtflags flags() const;
};

template<> struct char_traits<char> {
public:
    typedef int int_type;
    static bool __cdecl eq_int_type(const int_type &_Left, const int_type &_Right);
    static int_type eof() { return (-1); }
};

__declspec(noinline) bool __cdecl char_traits<char>::eq_int_type(
    const int_type &_Left, const int_type &_Right)
{
    return (_Left == _Right);
}

template<class _Elem, class _Traits> class basic_streambuf {
public:
    __declspec(dllimport) int sputc(char _Ch);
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
        ~sentry() { this->_Myostr._Osfx(); }    // no uncaught_exception test without exceptions
        operator bool() const { return _Ok; }

    private:
        bool _Ok;
    };
};

template<class _Traits>
basic_ostream<char, _Traits> &operator<<(basic_ostream<char, _Traits> &_Ostr, char _Ch)
{
    typedef char _Elem;
    typedef basic_ostream<_Elem, _Traits> _Myos;
    ios_base::iostate _State = ios_base::goodbit;
    const typename _Myos::sentry _Ok(_Ostr);

    if (_Ok)
        {	// state okay, insert
        streamsize _Pad = _Ostr.width() <= 1 ? 0 : _Ostr.width() - 1;

        if ((_Ostr.flags() & ios_base::adjustfield) != ios_base::left)
            for (; _State == ios_base::goodbit && 0 < _Pad;
                --_Pad)	// pad on left
                if (_Traits::eq_int_type(_Traits::eof(),
                    _Ostr.rdbuf()->sputc(_Ostr.fill())))
                    _State |= ios_base::badbit;

        if (_State == ios_base::goodbit
            && _Traits::eq_int_type(_Traits::eof(),
                _Ostr.rdbuf()->sputc(_Ch)))
            _State |= ios_base::badbit;

        for (; _State == ios_base::goodbit && 0 < _Pad;
            --_Pad)	// pad on right
            if (_Traits::eq_int_type(_Traits::eof(),
                _Ostr.rdbuf()->sputc(_Ostr.fill())))
                _State |= ios_base::badbit;
        }

    _Ostr.width(0);
    _Ostr.setstate(_State);
    return (_Ostr);
}

template basic_ostream<char, char_traits<char> > &operator<<(
    basic_ostream<char, char_traits<char> > &, char);

}  // namespace std

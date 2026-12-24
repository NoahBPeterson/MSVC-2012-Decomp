// @ 0x101bf3d0 exact
// build: ltcg /Zc:wchar_t- /EHs-c-
// std::operator<<(basic_ostream<unsigned short>&, unsigned short const*) from <ostream>.
// /Zc:wchar_t- makes wchar_t the same type as unsigned short. The original keeps every
// DLL member as an IAT call and expands only ~sentry (into _Osfx and ~_Sentry_base), so
// the std types are declared by hand: the DLL members without bodies, the local helpers
// (length, eq, the sentry constructor, ~_Sentry_base) as calls of their own.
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
    streamsize _Wide;

    // width() has its header body as in <xiosbase>; noinline keeps it the IAT call the
    // original makes, and with a body the build does not hold the IAT address in a register.
    __declspec(dllimport) __declspec(noinline) streamsize width() const { return _Wide; }
    __declspec(dllimport) streamsize width(streamsize _Newwidth);
    __declspec(dllimport) fmtflags flags() const;
};

template<> struct char_traits<unsigned short> {
public:
    typedef unsigned short char_type;
    typedef unsigned short int_type;
    static bool __cdecl eq(const char_type &_Left, const char_type &_Right);
    static unsigned int __cdecl length(const char_type *_First);
};

__declspec(noinline) bool __cdecl char_traits<unsigned short>::eq(
    const char_type &_Left, const char_type &_Right)
{
    return (_Left == _Right);
}

__declspec(noinline) unsigned int __cdecl char_traits<unsigned short>::length(
    const char_type *_First)
{
    const char_type *_Last = _First;
    while (*_Last != 0)
        ++_Last;
    return (unsigned int)(_Last - _First);
}

template<class _Elem, class _Traits> class basic_streambuf {
public:
    typedef typename _Traits::int_type int_type;
    __declspec(dllimport) int_type sputc(_Elem _Ch);
    __declspec(dllimport) streamsize sputn(const _Elem *_Ptr, streamsize _Count);
    __declspec(dllimport) virtual void _Unlock();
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
        _Sentry_base(_Myt &_Ostr) : _Myostr(_Ostr) {}
        __declspec(noinline) ~_Sentry_base()
        {
            if (_Myostr.rdbuf() != 0)
                _Myostr.rdbuf()->_Unlock();
        }
        _Myt &_Myostr;
    };

    class sentry : public _Sentry_base {
    public:
        __declspec(noinline) explicit sentry(_Myt &_Ostr) : _Sentry_base(_Ostr), _Ok(true) {}
        ~sentry() { this->_Myostr._Osfx(); }   // _HAS_EXCEPTIONS == 0
        operator bool() const { return _Ok; }

    private:
        bool _Ok;
    };
};

template<class _Elem, class _Traits>
basic_ostream<_Elem, _Traits>& operator<<(
    basic_ostream<_Elem, _Traits>& _Ostr, const _Elem *_Val)
{
    typedef basic_ostream<_Elem, _Traits> _Myos;

    ios_base::iostate _State = ios_base::goodbit;
    streamsize _Count = (streamsize)_Traits::length(_Val);
    streamsize _Pad = _Ostr.width() <= 0 || _Ostr.width() <= _Count
        ? 0 : _Ostr.width() - _Count;
    const typename _Myos::sentry _Ok(_Ostr);

    if (!_Ok)
        _State |= ios_base::badbit;
    else
    {
        if ((_Ostr.flags() & ios_base::adjustfield) != ios_base::left)
            for (; 0 < _Pad; --_Pad)
            {
                _Elem _Meta = (_Elem)_Ostr.rdbuf()->sputc(_Ostr.fill());
                if (_Traits::eq((const _Elem &)(_Elem)0xffff, _Meta))
                {
                    _State |= ios_base::badbit;
                    break;
                }
            }

        if (_State == ios_base::goodbit
            && _Ostr.rdbuf()->sputn(_Val, _Count) != _Count)
            _State |= ios_base::badbit;

        if (_State == ios_base::goodbit)
            for (; 0 < _Pad; --_Pad)
            {
                _Elem _Meta = (_Elem)_Ostr.rdbuf()->sputc(_Ostr.fill());
                if (_Traits::eq((const _Elem &)(_Elem)0xffff, _Meta))
                {
                    _State |= ios_base::badbit;
                    break;
                }
            }
        _Ostr.width(0);
    }

    _Ostr.setstate(_State);
    return (_Ostr);
}

template basic_ostream<unsigned short, char_traits<unsigned short> >&
operator<<(basic_ostream<unsigned short, char_traits<unsigned short> >&,
    const unsigned short *);

}  // namespace std

// build: ltcg
// @ 0x1023c4e0 exact
// std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::underflow
// The streambuf members come from msvcp110.dll; the original calls them through their
// import slots, so basic_streambuf is declared here as dllimport.

template<int Pool, class T> class UTCPoolAllocator {};

namespace std {

template<class E> struct char_traits;
template<> struct char_traits<char> {
    static int eof() { return -1; }
    static int to_int_type(char _Ch) { return (int)(unsigned char)_Ch; }
};

template<class E, class Tr>
class __declspec(dllimport) basic_streambuf {
public:
    typedef E char_type;
    typedef Tr traits_type;
    typedef int int_type;
    virtual ~basic_streambuf();
protected:
    // The library defines these in the class. The original did not expand them, so each one is
    // a call through its import slot; with a body c2 does not keep the slot's address in a register.
    __declspec(noinline) E *eback() const { return *_IGfirst; }
    __declspec(noinline) E *gptr() const { return *_IGnext; }
    __declspec(noinline) E *egptr() const { return *_IGnext + *_IGcount; }
    __declspec(noinline) E *pbase() const { return *_IPfirst; }
    __declspec(noinline) E *pptr() const { return *_IPnext; }
    __declspec(noinline) E *epptr() const { return *_IPnext + *_IPcount; }
    __declspec(noinline) void gbump(int _Off) { *_IGcount -= _Off; *_IGnext += _Off; }
    __declspec(noinline) void pbump(int _Off) { *_IPcount -= _Off; *_IPnext += _Off; }
    __declspec(noinline) void setg(E *_First, E *_Next, E *_Last)
    {
        *_IGfirst = _First;
        *_IGnext = _Next;
        *_IGcount = (int)(_Last - _Next);
    }
    void setp(E *_First, E *_Next, E *_Last);
private:
    E *_Gfirst;
    E *_Pfirst;
    E **_IGfirst;
    E **_IPfirst;
    E *_Gnext;
    E *_Pnext;
    E **_IGnext;
    E **_IPnext;
    int _Gcount;
    int _Pcount;
    int *_IGcount;
    int *_IPcount;
protected:
    void *_Plocale;
};

template<class E, class Tr, class Alloc>
class basic_stringbuf : public basic_streambuf<E, Tr> {
public:
    typedef basic_streambuf<E, Tr> _Mysb;
    typedef typename _Mysb::int_type int_type;
    typedef typename _Mysb::traits_type _Traits;
    enum _Strstate { _Noread = 0x4, _Append = 0x8, _Atend = 0x10 };
protected:
    virtual int_type underflow();
private:
    E *_Seekhigh;
    _Strstate _Mystate;
    Alloc _Al;
};

} // namespace std

int std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::underflow()
{   // get an element from stream, but don't point past it
    if (_Mysb::gptr() == 0)
        return _Traits::eof();       // no character buffer, fail
    else if (_Mysb::gptr() < _Mysb::egptr())
        return _Traits::to_int_type(*_Mysb::gptr());     // return buffered
    else if (_Mystate & _Noread || _Mysb::pptr() == 0
        || _Mysb::pptr() <= _Mysb::gptr() && _Seekhigh <= _Mysb::gptr())
        return _Traits::eof();      // can't read, fail
    else
        {   // extend read buffer into written area, then return buffered
        if (_Seekhigh < _Mysb::pptr())
            _Seekhigh = _Mysb::pptr();
        _Mysb::setg(_Mysb::eback(), _Mysb::gptr(), _Seekhigh);
        return _Traits::to_int_type(*_Mysb::gptr());
        }
}

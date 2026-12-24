// @ 0x10239b60 forced frame align pad
// build: ltcg
// std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> >::_Init
// from p2dpc.obj: set up the character buffer from [_Ptr, _Ptr + _Count).
// The shipped <sstream> _Init takes the private _Strstate enum; the original took a plain
// int, so the class is declared by hand with the original layout (_Seekhigh 0x38, _Mystate 0x3c).
// The streambuf members are called through their import slots in the original, so they are
// declared here as dllimport.
char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memcpy(void *, const void *, size_t);
template<int Pool, class T> class UTCPoolAllocator {
public:
    T *allocate(size_t n) const { return (T *)getmem(Pool, n * sizeof(T)); }
};

namespace std {

template<class T> struct char_traits;

template<> struct char_traits<char> {
    static char * __cdecl copy(char *, const char *, size_t);
};

template<class E, class Tr>
class __declspec(dllimport) basic_streambuf {
public:
    typedef E char_type;
    typedef Tr traits_type;
    virtual ~basic_streambuf();
protected:
    E *gptr() const;
    void setg(E *_First, E *_Next, E *_Last);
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
    typedef Tr _Traits;
    enum {
        _Noread = 4,                            // character array cannot be read
        _Constant = 2,                          // cannot write to the array
        _Atend = 0x10,                          // append at end of the array
        _Allocated = 1                          // the array is ours
    };
protected:
    void _Init(const E *_Ptr, unsigned int _Count, int _State);

    E *_Seekhigh;                               // 0x38
    int _Mystate;                               // 0x3c

private:
    Alloc _Al;
};

} // namespace std

// The CRT's char_traits<char>::copy (a memcpy), kept a call: the original's whole-program link
// passes the two pointers in registers (its private convention) although the name says __cdecl.
// Its body decides which registers the caller may still use after the call (the 4-byte
// clean-up is pop ecx).
__declspec(noinline) char * __cdecl std::char_traits<char>::copy(char *_Dest, const char *_Src, size_t _Count)
{
    return (char *)memcpy(_Dest, _Src, _Count);
}

template<class E, class Tr, class Alloc>
void std::basic_stringbuf<E, Tr, Alloc>::_Init(const E *_Ptr, unsigned int _Count, int _State)
{
    _Seekhigh = 0;
    _Mystate = _State;

    if (_Count != 0 && (_Mystate & (_Noread | _Constant)) != (_Noread | _Constant))
    {   // finite buffer that can be read or written, set it up
        E *_Pnew = _Al.allocate(_Count);
        _Traits::copy(_Pnew, _Ptr, _Count);
        _Seekhigh = _Pnew + _Count;

        if (!(_Mystate & _Noread))
            _Mysb::setg(_Pnew, _Pnew, _Pnew + _Count);   // setup read buffer
        if (!(_Mystate & _Constant))
        {   // setup write buffer, and maybe read buffer
            _Mysb::setp(_Pnew, (_Mystate & _Atend) ? _Pnew + _Count : _Pnew, _Pnew + _Count);
            if (_Mysb::gptr() == 0)
                _Mysb::setg(_Pnew, 0, _Pnew);
        }
        _Mystate |= _Allocated;
    }
}

template void std::basic_stringbuf<char, std::char_traits<char>,
    UTCPoolAllocator<8, char> >::_Init(const char *, unsigned int, int);

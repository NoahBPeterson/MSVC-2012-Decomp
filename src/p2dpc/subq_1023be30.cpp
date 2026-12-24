// build: ltcg
// @ 0x1023be30 exact
// std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short>>::seekoff
// The streambuf members and _BADOFF come from msvcp110.dll; the original calls them
// through their import slots, so they are declared here as dllimport.

template<int Pool, class T> class UTCPoolAllocator {};

namespace std {

template<class T> struct char_traits;

struct ios_base {
    enum seekdir { beg, cur, end };
    enum openmode { in = 0x01, out = 0x02 };
};

template<class _Statetype>
class fpos {
public:
    fpos(long long _Off = 0) : _Myoff(_Off), _Fpos(0), _Mystate(0) {}
private:
    long long _Myoff;
    long long _Fpos;
    _Statetype _Mystate;
};

template<class E, class Tr>
class __declspec(dllimport) basic_streambuf {
public:
    typedef E char_type;
    typedef Tr traits_type;
    virtual ~basic_streambuf();
protected:
    // The header bodies of <streambuf>; noinline keeps each the import call the original
    // makes, and with a body the build does not hold the import's address in a register.
    __declspec(noinline) E *eback() const { return *_IGfirst; }
    __declspec(noinline) E *gptr() const { return *_IGnext; }
    __declspec(noinline) E *pbase() const { return *_IPfirst; }
    __declspec(noinline) E *pptr() const { return *_IPnext; }
    __declspec(noinline) E *epptr() const { return *_IPnext + *_IPcount; }
    __declspec(noinline) void gbump(int _Off) { *_IGcount -= _Off; *_IGnext += _Off; }
    __declspec(noinline) void pbump(int _Off) { *_IPcount -= _Off; *_IPnext += _Off; }
    __declspec(noinline) void setp(E *_First, E *_Next, E *_Last)
    {
        *_IPfirst = _First;
        *_IPnext = _Next;
        *_IPcount = (int)(_Last - _Next);
    }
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

extern __declspec(dllimport) const long long _BADOFF;

template<class E, class Tr, class Alloc>
class basic_stringbuf : public basic_streambuf<E, Tr> {
public:
    typedef basic_streambuf<E, Tr> _Mysb;
    typedef int _Strstate;
protected:
    virtual fpos<int> seekoff(long long _Off, int _Way, int _Which);
private:
    E *_Seekhigh;
    _Strstate _Mystate;
    Alloc _Al;
};

} // namespace std

std::fpos<int> std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> >::seekoff(
    long long _Off, int _Way, int _Which)
{
    if (_Mysb::pptr() != 0 && _Seekhigh < _Mysb::pptr())
        _Seekhigh = _Mysb::pptr();	// update high-water pointer

    if (_Which & ios_base::in && _Mysb::gptr() != 0)
    {	// position within read buffer
        if (_Way == ios_base::end)
            _Off += (long long)(_Seekhigh - _Mysb::eback());
        else if (_Way == ios_base::cur && (_Which & ios_base::out) == 0)
            _Off += (long long)(_Mysb::gptr() - _Mysb::eback());
        else if (_Way != ios_base::beg)
            _Off = _BADOFF;

        if (0 <= _Off && _Off <= _Seekhigh - _Mysb::eback())
        {	// change read position
            _Mysb::gbump((int)(_Mysb::eback() - _Mysb::gptr() + _Off));
            if (_Which & ios_base::out && _Mysb::pptr() != 0)
                _Mysb::setp(_Mysb::pbase(), _Mysb::gptr(), _Mysb::epptr());
        }
        else
            _Off = _BADOFF;
    }
    else if (_Which & ios_base::out && _Mysb::pptr() != 0)
    {	// position within write buffer
        if (_Way == ios_base::end)
            _Off += (long long)(_Seekhigh - _Mysb::eback());
        else if (_Way == ios_base::cur)
            _Off += (long long)(_Mysb::pptr() - _Mysb::eback());
        else if (_Way != ios_base::beg)
            _Off = _BADOFF;

        if (0 <= _Off && _Off <= _Seekhigh - _Mysb::eback())
            _Mysb::pbump((int)(_Mysb::eback() - _Mysb::pptr() + _Off));
        else
            _Off = _BADOFF;
    }
    else if (_Off != 0)
        _Off = _BADOFF;	// neither read nor write buffer selected, fail

    return fpos<int>(_Off);
}

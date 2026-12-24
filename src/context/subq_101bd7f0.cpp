// build: ltcg /Zc:wchar_t-
#include <stdlib.h>
#include <limits.h>
#include <stddef.h>
#include <string.h>

void *__fastcall p2malloc(unsigned);

template<int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template<class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    pointer allocate(size_type n) const { return (pointer)p2malloc((unsigned)(n * sizeof(T))); }
    void deallocate(pointer p, size_type) const { free(p); }
};

namespace std {

template<class T> struct char_traits;

template<>
struct char_traits<unsigned short> {
    typedef unsigned short char_type;
    typedef unsigned short int_type;
    static bool __cdecl eq(const char_type &a, const char_type &b);
    static char_type __cdecl not_eof(const char_type &c);
    static char_type *__cdecl copy(char_type *d, const char_type *s, unsigned int n);
    static char_type eof() { return (char_type)-1; }
};

template<class E, class Tr>
class __declspec(dllimport) basic_streambuf {
public:
    typedef E char_type;
    typedef Tr traits_type;
    typedef typename Tr::int_type int_type;
    virtual ~basic_streambuf();
protected:
    E *eback() const;
    E *gptr() const;
    E *pbase() const;
    E *pptr() const;
    E *epptr() const;
    void setg(E *first, E *next, E *last);
    void setp(E *first, E *last);
    void setp(E *first, E *next, E *last);
    E *_Pninc();
    virtual int_type overflow(int_type c);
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
    typedef basic_stringbuf<E, Tr, Alloc> _Myt;
    typedef Alloc allocator_type;
    typedef basic_streambuf<E, Tr> _Mysb;
    enum { _Allocated = 1, _Constant = 2, _Noread = 4, _Append = 8, _Atend = 16 };
    typedef int _Strstate;
    typedef typename Tr::int_type int_type;
protected:
    virtual int_type overflow(int_type _Meta);
private:
    enum { _MINSIZE = 32 };
    E *_Seekhigh;
    _Strstate _Mystate;
    allocator_type _Al;
};

} // namespace std

__declspec(noinline) bool std::char_traits<unsigned short>::eq(const char_type &a, const char_type &b)
{
    return a == b;
}

__declspec(noinline) unsigned short std::char_traits<unsigned short>::not_eof(const char_type &c)
{
    return c == (char_type)-1 ? 0 : c;
}

__declspec(noinline) unsigned short *std::char_traits<unsigned short>::copy(char_type *d, const char_type *s, unsigned int n)
{
    return n == 0 ? d : (char_type *)memcpy(d, s, n * sizeof(char_type));
}

// @ 0x101bd7f0 open 82% regalloc: with `recalc * on` (import slots not kept in registers) one instruction is left: ours reuses edx for &_Meta after eq, the original computes the address again
unsigned short std::basic_stringbuf<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<48, unsigned short> >::overflow(unsigned short _Meta)
{
    if (_Mystate & _Constant)
        return (unsigned short)-1;
    if (char_traits<unsigned short>::eq(char_traits<unsigned short>::eof(), _Meta))
        return (char_traits<unsigned short>::not_eof(_Meta));

    if (_Mystate & _Append
        && _Mysb::pptr() != 0 && _Mysb::pptr() < _Seekhigh)
        _Mysb::setp(_Mysb::pbase(), _Seekhigh, _Mysb::epptr());

    if (_Mysb::pptr() != 0
        && _Mysb::pptr() < _Mysb::epptr())
    {
        *_Mysb::_Pninc() = _Meta;
        return (_Meta);
    }
    else
    {
        size_t _Oldsize = _Mysb::pptr() == 0
            ? 0 : _Mysb::epptr() - _Mysb::eback();
        size_t _Newsize = _Oldsize;
        size_t _Inc = _Newsize / 2 < _MINSIZE
            ? _MINSIZE : _Newsize / 2;

        while (0 < _Inc && INT_MAX - _Inc < _Newsize)
            _Inc /= 2;
        if (_Inc == 0)
            return ((unsigned short)-1);

        _Newsize += _Inc;

        unsigned short *_Newptr = _Al.allocate(_Newsize);
        unsigned short *_Oldptr = _Mysb::eback();

        if (0 < _Oldsize)
            char_traits<unsigned short>::copy(_Newptr, _Oldptr, _Oldsize);

        if (_Oldsize == 0)
        {
            _Seekhigh = _Newptr;
            _Mysb::setp(_Newptr, _Newptr + _Newsize);
            if (_Mystate & _Noread)
                _Mysb::setg(_Newptr, 0, _Newptr);
            else
                _Mysb::setg(_Newptr, _Newptr, _Newptr + 1);
        }
        else
        {
            _Seekhigh = _Newptr + (_Seekhigh - _Oldptr);
            _Mysb::setp(_Newptr + (_Mysb::pbase() - _Oldptr),
                _Newptr + (_Mysb::pptr() - _Oldptr),
                _Newptr + _Newsize);
            if (_Mystate & _Noread)
                _Mysb::setg(_Newptr, 0, _Newptr);
            else
                _Mysb::setg(_Newptr,
                    _Newptr + (_Mysb::gptr() - _Oldptr),
                    _Mysb::pptr() + 1);
        }

        if (_Mystate & _Allocated)
            _Al.deallocate(_Oldptr, _Oldsize);
        _Mystate |= _Allocated;

        *_Mysb::_Pninc() = _Meta;
        return (_Meta);
    }
}

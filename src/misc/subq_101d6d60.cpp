// build: ltcg
// @ 0x101d6d60 forced frame align pad
// std::vector<TimingInfo, UTCPoolAllocator<8, TimingInfo> >::_Reallocate(unsigned)
// from misc.obj. TimingInfo is a local type of GenerateCodeGenSummary (local
// scope 4); the outer function is shaped like the one in subq_101d6d30.cpp to
// put it there. _Orphan_all is an import here, so _Container_base0 declares it
// out of line (same convention as src/dpcdbg/subq_10240750.cpp).

#include <new>
#include "largeinteger.h"

struct tagSYMBOL;

char *__fastcall getmem(unsigned pool, unsigned size);

template <int Pool, class T> class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef unsigned size_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}
};

namespace std {

template <class T1, class T2> struct pair { T1 first; T2 second; };
template <class K, class V, class P, class A> class map {};

struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};

template <class T, class A>
class vector : public _Container_base0 {
public:
    typedef T *pointer;
    typedef unsigned size_type;
protected:
    pointer _Myfirst;
    pointer _Mylast;
    pointer _Myend;
    A _Alval;

    template <class Iter> pointer _Umove(Iter _First, Iter _Last, pointer _Ptr);
    void _Reallocate(size_type _Count);
};

template <class T, class A>
template <class Iter>
__declspec(noinline) typename vector<T, A>::pointer vector<T, A>::_Umove(Iter _First, Iter _Last, pointer _Ptr)
{
    for (; _First != _Last; ++_First, ++_Ptr)
        new ((void *)_Ptr) T(*_First);
    return _Ptr;
}

template <class T, class A>
void vector<T, A>::_Reallocate(size_type _Count)
{
    pointer _Ptr = this->_Alval.allocate(_Count);
    this->_Umove(this->_Myfirst, this->_Mylast, _Ptr);
    size_type _Size = this->_Mylast - this->_Myfirst;
    this->_Orphan_all();
    this->_Myend = _Ptr + _Count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}

} // namespace std

typedef std::map<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<tagSYMBOL *>,
    UTCPoolAllocator<48, std::pair<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > > TimingMap;

template <class T, class A>
class vector_probe : public std::vector<T, A> {
public:
    void reallocate(unsigned n) { this->_Reallocate(n); }
};

void GenerateCodeGenSummary(const TimingMap &timings, __int64 total)
{
    for (int pass = 0; pass < 1; ++pass)
    {
        struct TimingInfo {
            __int64 begin;
            __int64 end;
        };
        vector_probe<TimingInfo, UTCPoolAllocator<8, TimingInfo> > v;
        v.reallocate((unsigned)total);
    }
    (void)timings;
    (void)total;
}

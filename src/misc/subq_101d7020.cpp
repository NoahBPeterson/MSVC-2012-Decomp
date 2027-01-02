// build: ltcg
// @ 0x101d7020 forced frame align pad
// std::vector<TimingInfo, UTCPoolAllocator<8, TimingInfo> >::push_back(TimingInfo&&)
// from misc.obj. TimingInfo is a local type of GenerateCodeGenSummary (local
// scope 4); the outer function is shaped like the one in subq_101d5270.cpp to
// put it there. The std pieces are hand-declared so the calls keep the
// original's ICF-folded names: vector<unsigned long>::_Inside, and the
// allocator sits at offset 0 (empty base), so construct gets `this` in ecx.
#define _HAS_EXCEPTIONS 0
#include <map>
#include <utility>
#include <new>
#include "largeinteger.h"

struct tagSYMBOL;

char *getmem(unsigned pool, unsigned size);

template <class T> class UTCPoolAllocatorBase {
public:
    typedef T *pointer;
    template <class U> __declspec(noinline) void construct(pointer const p, U &&value) const
    { new ((void *)p) T(std::forward<U>(value)); }
    void destroy(pointer p) const { p->~T(); }
};

template <int Pool, class T> class UTCPoolAllocator : public UTCPoolAllocatorBase<T> {
public:
    typedef T value_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(size_type n) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    pointer allocate(size_type n, const void *) const { return (pointer)getmem(Pool, n * sizeof(T)); }
    void deallocate(pointer, size_type) const {}
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
};

namespace std {

template<class _Ty, class _Alloc> class vector : public _Alloc {
    template<class, class> friend class vector;
protected:
    bool _Inside(const _Ty *) const;
    void _Reserve(unsigned);
public:
    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
    void push_back(_Ty &&_Val)
    {
        if (((const vector<unsigned long, allocator<unsigned long> > *)this)->_Inside((const unsigned long *)&_Val))
        {
            unsigned _Idx = (unsigned)(&_Val - _Myfirst);
            if (_Mylast == _Myend)
                _Reserve(1);
            this->construct(_Mylast, std::forward<_Ty>(_Myfirst[_Idx]));
            ++_Mylast;
        }
        else
        {
            if (_Mylast == _Myend)
                _Reserve(1);
            this->construct(_Mylast, std::forward<_Ty>(_Val));
            ++_Mylast;
        }
    }
};

}

typedef std::vector<unsigned long, std::allocator<unsigned long> > UlongVec;

template<class _Ty, class _Alloc>
__declspec(noinline) void std::vector<_Ty, _Alloc>::_Reserve(unsigned)
{
    // constant-count clone: the count is never read; the three fields may change
    _Ty *p = _Myfirst;
    _Myend = p + 1;
    _Mylast = p;
    _Myfirst = p;
}

typedef std::map<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<tagSYMBOL *>,
    UTCPoolAllocator<48, std::pair<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > > TimingMap;

void GenerateCodeGenSummary(const TimingMap &timings, __int64 total)
{
    for (int pass = 0; pass < 1; ++pass)
    {
        struct TimingInfo {
            __int64 begin;
            __int64 end;
        };
#pragma inline_depth(0)
        std::vector<TimingInfo, UTCPoolAllocator<8, TimingInfo> > v;
        TimingInfo info = { 0, 0 };
        v.push_back(std::move(info));
#pragma inline_depth()
    }
    (void)timings;
    (void)total;
}

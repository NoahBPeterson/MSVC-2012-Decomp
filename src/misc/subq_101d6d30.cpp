// build: ltcg
// @ 0x101d6d30 exact
// std::vector<TimingInfo, UTCPoolAllocator<8, TimingInfo> >::_Grow_to(unsigned)
// from misc.obj. TimingInfo is a local type of GenerateCodeGenSummary (local
// scope 4); the outer function is shaped like the one in subq_101d5270.cpp to
// put it there.
#define _HAS_EXCEPTIONS 0
#include <map>
#include <utility>
#include <new>
#include <vector>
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
        v.push_back(info);
#pragma inline_depth()
    }
    (void)timings;
    (void)total;
}

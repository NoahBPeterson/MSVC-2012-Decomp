// @ 0x101d4f20 forced shrinkwrap off; conv ??$_Insertion_sort1@PAUTimingInfo@?3??GenerateCodeGenSummary@@YIXABV?$map@PAUtagSYMBOL@@U?$pair@T_LARGE_INTEGER@@T1@@std@@U?$less@PAUtagSYMBOL@@@3@V?$UTCPoolAllocator@$0DA@U?$pair@PAUtagSYMBOL@@U?$pair@T_LARGE_INTEGER@@T1@@std@@@std@@@@@std@@_J@Z@V<lambda_9fa8879af373473040e07f1e47e60646>@@U1?3??2@YIX01@Z@@std@@YIXPAUTimingInfo@?3??GenerateCodeGenSummary@@YIXABV?$map@PAUtagSYMBOL@@U?$pair@T_LARGE_INTEGER@@T1@@std@@U?$less@PAUtagSYMBOL@@@3@V?$UTCPoolAllocator@$0DA@U?$pair@PAUtagSYMBOL@@U?$pair@T_LARGE_INTEGER@@T1@@std@@@std@@@@@0@_J@Z@2V<lambda_9fa8879af373473040e07f1e47e60646>@@2@Z dead=3
// std::_Sort<TimingInfo *, int, <lambda> > from misc.obj: the timing sort of
// GenerateCodeGenSummary. The comparator lambda's name is a hash of the original TU
// text, so it is declared here under that exact name; TimingInfo is local scope 4 of
// the outer function (shaped as in subq_101d6d30.cpp), which puts it in the name too.
#define _HAS_EXCEPTIONS 0
#include <map>
#include <utility>
#include <new>
#include <vector>
#include <algorithm>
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

#pragma warning(disable:4483)
class __identifier("<lambda_9fa8879af373473040e07f1e47e60646>") {
public:
    template <class T> bool operator()(const T &, const T &) const;
    };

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
        struct _EmptyComparator {
            };
        _EmptyComparator tag;
        std::sort(v.begin(), v.end(),
            reinterpret_cast<__identifier("<lambda_9fa8879af373473040e07f1e47e60646>") &>(tag));
#pragma inline_depth()
    }
    (void)timings;
    (void)total;
}

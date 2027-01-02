// @ 0x101d5270 exact
// build: ltcg
// std::_Uninit_move<TimingInfo *, TimingInfo *, UTCPoolAllocator<8, TimingInfo>, TimingInfo>
// (nonscalar tag), the move loop used when a vector<TimingInfo> grows. TimingInfo is a
// local type of GenerateCodeGenSummary; its enclosing scope number is part of the
// mangled name, so the outer function here is shaped to put it in local scope 4.
// UTCPoolAllocator derives from UTCPoolAllocatorBase<T>, whose out-of-line
// construct(T *const, U &&) is the call the original keeps in the loop.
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
        TimingInfo *first = 0, *last = 0, *dest = 0;
        std::_Wrap_alloc<UTCPoolAllocator<8, TimingInfo> > al;
        typedef TimingInfo *(*UninitMove)(TimingInfo *, TimingInfo *, TimingInfo *,
            std::_Wrap_alloc<UTCPoolAllocator<8, TimingInfo> > &, TimingInfo *, std::_Nonscalar_ptr_iterator_tag);
        UninitMove move = &std::_Uninit_move<TimingInfo *, TimingInfo *, UTCPoolAllocator<8, TimingInfo>, TimingInfo>;
        move(first, last, dest, al, 0, std::_Nonscalar_ptr_iterator_tag());
    }
    (void)timings;
    (void)total;
}

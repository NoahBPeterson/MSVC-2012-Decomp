// build: ltcg
// @ 0x101d6dc0 forced 0,1,2,3,4; frame align pad
// std::vector<TimingInfo, UTCPoolAllocator<8, TimingInfo> >::_Reserve(unsigned)
// from misc.obj. TimingInfo is a local type of GenerateCodeGenSummary (local
// scope 4); the outer function is shaped like the one in subq_101d5270.cpp to
// put it there. _Count is LTCG-folded to 1 (the push_back growth), so it is
// never read. _Xlen is the shared vector<char>::_Xlen the original's call was
// ICF-folded to, so the vector below is hand-declared and calls that one.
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



namespace std {

template <class _Ty, class _Alloc>
class vector
{	// hand-declared: only the members the original _Reserve touches
public:
    typedef unsigned int size_type;
    typedef _Ty value_type;
    typedef _Ty *pointer;

    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}

    void GrowOne()
        {	// what push_back does when the vector is full
        _Reserve(1);
        }

protected:
    template <class, class> friend class vector;

    size_type _Unused_capacity() const
        {	// capacity for more elements
        return (_Myend - _Mylast);
        }

    size_type size() const
        {	// number of elements
        return (_Mylast - _Myfirst);
        }

    size_type max_size() const
        {	// maximum possible size
        return (_Alloc().max_size());
        }

    __declspec(noinline) size_type _Grow_to(size_type _Count) const;
    __declspec(noinline) void _Reallocate(size_type _Count);

    void _Reserve(size_type _Count)
        {	// ensure room for _Count new elements, grow exponentially
        if (_Unused_capacity() < _Count)
            {	// need more room, try to increase
            if (max_size() - size() < _Count)
                ((vector<char, allocator<char> > *)this)->_Xlen();
            _Reallocate(_Grow_to(size() + _Count));
            }
        }

    __declspec(noreturn) __declspec(noinline) void _Xlen() const
        {	// report a length_error (the original call target; body not part of the match)
        _Xlength_error("vector<T> too long");
        }

    _Ty *_Myfirst;
    _Ty *_Mylast;
    _Ty *_Myend;
};

template <class _Ty, class _Alloc>
typename vector<_Ty, _Alloc>::size_type vector<_Ty, _Alloc>::_Grow_to(size_type _Count) const
{	// grow by 50% or at least to _Count
    size_type _Capacity = _Unused_capacity() + size();
    _Capacity = max_size() - _Capacity / 2 < _Capacity
        ? max_size() : _Capacity + _Capacity / 2;	// try to grow by 50%
    if (_Capacity < _Count)
        _Capacity = _Count;
    return (_Capacity);
}

template <class _Ty, class _Alloc>
void vector<_Ty, _Alloc>::_Reallocate(size_type _Count)
{	// move to array of exactly _Count elements
    size_type _Oldsize = size();
    pointer _Newvec = _Alloc().allocate(_Count);
    for (size_type _Idx = 0; _Idx < _Oldsize; ++_Idx)
        _Newvec[_Idx] = _Myfirst[_Idx];
    _Alloc().deallocate(_Myfirst, _Unused_capacity() + _Oldsize);
    _Myfirst = _Newvec;
    _Mylast = _Newvec + _Oldsize;
    _Myend = _Newvec + _Count;
}

}

void GenerateCodeGenSummary(const TimingMap &timings, __int64 total)
{
    for (int pass = 0; pass < 1; ++pass)
    {
        struct TimingInfo {
            __int64 begin;
            __int64 end;
        };
        std::vector<TimingInfo, UTCPoolAllocator<8, TimingInfo> > v;
        v.GrowOne();
    }
    (void)timings;
    (void)total;
}

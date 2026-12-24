// build: ltcg /Ob1
// @ 0x101d4bd0 exact
// @ 0x101d4c50 forced counts entry=0 fill; speed off; frame align pad
// @ 0x101d4cd0 forced frame align pad
// @ 0x101d4d30 exact
// @ 0x101d4db0 forced counts entry=0 fill; speed off
// @ 0x101d4e70 exact
// @ 0x101d4ea0 forced counts entry=0 fill; speed off
// @ 0x101d4ed0 exact
// @ 0x101d4ff0 exact
// @ 0x101d5050 exact
// @ 0x101d5560 exact
// std::sort of the timings in GenerateCodeGenSummary (misc.obj): the pieces of the library's sort for its local 16-byte
// TimingInfo and its comparator lambda. The lambda's name is a hash of the original source, so it is declared here under
// that name; TimingInfo has to be in the function's local scope 4, which is part of every name (as in subq_101d4f20.cpp).
#define _HAS_EXCEPTIONS 0
// std::_Move is inlined in the original also where the code never ran; this compiler declines that when it is given a
// profile that says so, unless the function is __forceinline.
#define _ALLOW_KEYWORD_MACROS
#define inline __forceinline
#include <type_traits>
#undef inline
#include <map>
#include <utility>
#include <algorithm>

// Like _Move above: inlined in the original.
namespace std {
template <class T> __forceinline T *_Move_backward(T *first, T *last, T *dest)
{
    _Nonscalar_ptr_iterator_tag category;
    return _Move_backward(first, last, dest, category);
}
}

struct tagSYMBOL;
union _LARGE_INTEGER { struct { unsigned LowPart; long HighPart; } u; long long QuadPart; };

template <int Pool, class T> class UTCPoolAllocator {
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
};

typedef std::map<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<tagSYMBOL *>,
    UTCPoolAllocator<48, std::pair<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > > TimingMap;

#pragma warning(disable:4483)
class __identifier("<lambda_9fa8879af373473040e07f1e47e60646>") {
public:
    // the lambda's operator(), which has no public name: slowest first
    template <class T> __declspec(noinline) bool sub_101d5560(const T &left, const T &right) const
    {
        return left.seconds > right.seconds;
    }
    template <class T> __forceinline bool operator()(const T &left, const T &right) const
    {
        return sub_101d5560(left, right);
    }
};

void *volatile g_timings;      // stands for the vector the original fills
void GenerateCodeGenSummary(const TimingMap &timings, __int64 total)
{
    for (int pass = 0; pass < 1; ++pass)
    {
        struct TimingInfo {
            __int64 begin;
            double seconds;
        };
        TimingInfo *first = (TimingInfo *)g_timings, *last = (TimingInfo *)g_timings;
        __identifier("<lambda_9fa8879af373473040e07f1e47e60646>") slower;
        std::sort(first, last, slower);
    }
}

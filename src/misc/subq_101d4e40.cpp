// @ 0x101d4e40 exact
// std::_Move_backward over TimingInfo values (misc.obj). TimingInfo is a local
// 16-byte struct of GenerateCodeGenSummary, so the elements move four dwords at
// a time; the comparator lambda of that function sits in the enclosing scope.
#include <algorithm>
#include <map>
#include <utility>
#include "largeinteger.h"

struct tagSYMBOL;
template <int Pool, class T>
class UTCPoolAllocator {
public:
    typedef T value_type;
    typedef T *pointer;
    template <class U> struct rebind { typedef UTCPoolAllocator<Pool, U> other; };
    UTCPoolAllocator() {}
    template <class U> UTCPoolAllocator(const UTCPoolAllocator<Pool, U> &) {}
    pointer allocate(unsigned n) { return (pointer)0; }
    void deallocate(pointer, unsigned) {}
};

typedef std::map<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<tagSYMBOL *>,
    UTCPoolAllocator<48, std::pair<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > > SymbolTimes;

void GenerateCodeGenSummary(const SymbolTimes &symbols, __int64 count)
{
    {
        {
            struct TimingInfo {
                __int64 begin;
                double seconds;
            };
            TimingInfo values[4];
            std::sort(values, values + 4,
                [](TimingInfo &left, TimingInfo &right)
                { return left.seconds > right.seconds; });
            std::move_backward(values, values + 4, values + 4);
        }
    }
}

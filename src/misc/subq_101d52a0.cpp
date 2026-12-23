// @ 0x101d52a0 exact
// UTCPoolAllocatorBase<TimingInfo>::construct<TimingInfo> from misc.obj.
// TimingInfo is a local struct of GenerateCodeGenSummary, so the enclosing
// function is repeated here: its signature and the local scope number are part
// of the mangled name (see subq_101d4c50.cpp).
#include <map>
#include <utility>
#include "pool.h"

struct tagSYMBOL;

union _LARGE_INTEGER { struct { unsigned LowPart; long HighPart; } u; long long QuadPart; };

template <class T> class UTCPoolAllocatorBase {
public:
    template <class U> __declspec(noinline) void construct(U *const p, U &&v) const;
};

template <class T>
template <class U>
void UTCPoolAllocatorBase<T>::construct(U *const p, U &&v) const
{
    if (p != 0)
        ::new ((void *)p) U(std::forward<U>(v));
}

void __fastcall GenerateCodeGenSummary(
    const std::map<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER>, std::less<tagSYMBOL *>,
        UTCPoolAllocator<48, std::pair<tagSYMBOL *, std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > > &symbols,
    __int64 total)
{
    {
        {
            struct TimingInfo {
                _LARGE_INTEGER cycles;
                double seconds;
            };

            UTCPoolAllocatorBase<TimingInfo> alloc;
            TimingInfo info = TimingInfo();
            alloc.construct(&info, TimingInfo());
        }
    }
}

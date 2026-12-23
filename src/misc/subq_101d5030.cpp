// build: ltcg
// @ 0x101d5030 exact
// std::vector<TimingInfo, UTCPoolAllocator<8, TimingInfo> >::_Umove<TimingInfo *>:
// the move-construct helper vector calls when it reallocates, instantiated by
// GenerateCodeGenSummary (misc.obj) for its local TimingInfo array.
// The enclosing signature, the nested blocks and the TimingInfo layout exist
// only so the instantiation's mangled name matches the original's.
#include <map>
#include <vector>
#include "pool.h"

struct tagSYMBOL;

union _LARGE_INTEGER { struct { unsigned LowPart; long HighPart; } u; long long QuadPart; };

// Signature from the mangled name of the enclosing function:
// void __fastcall GenerateCodeGenSummary(const std::map<tagSYMBOL *, std::pair<_LARGE_INTEGER,
//     _LARGE_INTEGER>, std::less<tagSYMBOL *>, UTCPoolAllocator<48, std::pair<tagSYMBOL *,
//     std::pair<_LARGE_INTEGER, _LARGE_INTEGER> > > > &, __int64)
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

            std::vector<TimingInfo, UTCPoolAllocator<8, TimingInfo> > timings;
            TimingInfo info = { { 0 }, 0.0 };
            timings.reserve(4);
            timings.push_back(info);
        }
    }
}

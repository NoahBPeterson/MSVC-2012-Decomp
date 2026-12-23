// build: /GS /Zc:wchar_t- /EHs-c-
// @ 0x10229b80 exact
// @ 0x10229b20 exact
// @ 0x101c0920 exact
// @ 0x101c0950 exact
// @ 0x10223390 exact
#include "pool.h"
#include <sstream>

struct callStubInfo {
    unsigned fields[2];
    unsigned long line;
    wchar_t *callSite;
    wchar_t *GetModuleName();
};
callStubInfo *sub_102342d0();
template<int Pool, class T> T *AllocateArray(unsigned);
typedef UTCPoolAllocator<8, wchar_t> WidePool;
typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, WidePool> WideStream;
template<> __declspec(noinline) void std::basic_string<wchar_t, std::char_traits<wchar_t>, WidePool>::_Tidy(bool, unsigned);

// @ 0x10233cc0 forced inline ??_D?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$07G@@@std@@QAEXXZ no; conv ??0?$basic_stringstream@GU?$char_traits@G@std@@V?$UTCPoolAllocator@$07G@@@std@@QAE@H@Z dead=1,2; conv ??$?6GU?$char_traits@G@std@@@std@@YIAAV?$basic_ostream@GU?$char_traits@G@std@@@0@AAV10@PBG@Z align; frame align on
wchar_t *GetDPCallSiteInfoStr()
{
    if (!sub_102342d0()->callSite) {
        WideStream stream;
        stream << sub_102342d0()->GetModuleName() << L"(" << sub_102342d0()->line << L")";
        wchar_t *result = AllocateArray<0, wchar_t>(stream.str().size() + 1);
        wcscpy_s(result, stream.str().size() + 1, stream.str().c_str());
        sub_102342d0()->callSite = result;
    }
    return sub_102342d0()->callSite;
}

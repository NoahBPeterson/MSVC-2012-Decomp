// build: ltcg /Oy /Zc:wchar_t- /GS /EHs-c-
// Builds (once) the "<module>: <n>" text that names a DPC call site.
#include "pool.h"
#include <sstream>

typedef std::basic_stringstream<unsigned short, std::char_traits<unsigned short>, UTCPoolAllocator<8, unsigned short> > WideStream;

template <int N, class T> T *__fastcall AllocateArray(unsigned n);

struct callStubInfo {
    unsigned short *moduleNameWide;
    const char *moduleName;
    unsigned short *__thiscall GetModuleName();
};

struct DPCCallSiteState : callStubInfo {
    int field_8;
    unsigned short *callSiteInfoStr;    // 0xc
};

extern "C" DPCCallSiteState *__fastcall sub_102342d0();
extern unsigned short g_1003d99c[];
extern unsigned short g_1003d998[];

// @ 0x10233cc0 open 82% inline: original keeps the stringstream destructor ??_D as a call (many callers DLL-wide) and zero in ebx; a one-file ltcg build inlines it
unsigned short *__fastcall GetDPCallSiteInfoStr()
{
    if (!sub_102342d0()->callSiteInfoStr) {
        __declspec(align(8)) WideStream ss;   // 8-byte aligned local: gives the original's "and esp, -8" frame (docs/codegen.md, The frame)
        ss << sub_102342d0()->GetModuleName() << g_1003d99c << sub_102342d0()->field_8 << g_1003d998;
        unsigned short *buf = AllocateArray<0, unsigned short>(ss.str().size() + 1);
        wcscpy_s(buf, ss.str().size() + 1, ss.str().c_str());
        sub_102342d0()->callSiteInfoStr = buf;
    }
    return sub_102342d0()->callSiteInfoStr;
}

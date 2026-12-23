// build: /GS /Zc:wchar_t-
// Loads the compiler's message library from beside the program, or else from the search path.
#include <string.h>
#pragma intrinsic(wcslen)
struct HINSTANCE__;
extern "C" __declspec(dllimport) HINSTANCE__ *__stdcall GetModuleHandleW(const unsigned short *);
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(HINSTANCE__ *, unsigned short *, unsigned long);
HINSTANCE__ *LoadSearchPath(unsigned short *, unsigned);
namespace VCUtil {
long LoadUILibrary(const unsigned short *, const unsigned short *, unsigned long, HINSTANCE__ **, unsigned short *, unsigned, unsigned short *, unsigned short *(*)(unsigned short *, unsigned short *));
}
// @ 0x101b3960 forced 0,1,2,4,7,5,6,8,10,3/9; frame align pad; conv ?LoadUILibrary@VCUtil@@YIJPBG0KPAPAUHINSTANCE__@@PAGI2P6IPAG22@Z@Z dead=1,2,5,6,7; conv ?LoadSearchPath@@YIPAUHINSTANCE__@@PAGI@Z dead=1
HINSTANCE__ *LoadCLUI(unsigned short *name, unsigned flags)
{
    HINSTANCE__ *library = 0;
    unsigned short path[260];
    unsigned short found[260];
    GetModuleFileNameW(GetModuleHandleW(0), path, 260);
    unsigned length = wcslen(path);
    if (length >= 259)
        length = 259;
    unsigned short *end = &path[length - 1];
    while (*end != '\\' && end != path)
        end--;
    *end = 0;
    VCUtil::LoadUILibrary(path, name, flags, &library, found, 260, 0, 0);
    if (!library)
        library = LoadSearchPath(found, 260);
    return library;
}

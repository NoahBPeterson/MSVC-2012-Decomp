// build: /GS
#include "list.h"
#include "context.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> RTC_GZFlag;

extern "C" {
int __declspec(dllimport) __cdecl strcpy_s(char *dst, unsigned size, const char *src);
int __declspec(dllimport) __cdecl strcat_s(char *dst, unsigned size, const char *src);
}

// @ 0x101ce5d0 forced frame align pad
void LiDumpFuncOpts()
{
    char buf[0x32];
    LiStartComment();
    LiPrint(" Function compile flags: ");
    strcpy_s(buf, 0x32, "/O");
    strcat_s(buf, 0x32, tlsContext.optimizing && !FWvmSafe.value ? "g" : "d");
    strcat_s(buf, 0x32, tlsContext.favorSpeed ? "t" : "s");
    if (tlsContext.optimizeG)
        strcat_s(buf, 0x32, "p");
    if (tlsContext.tls_dcf8)
        strcat_s(buf, 0x32, "y");
    if (tlsContext.runtimeChecks) {
        strcat_s(buf, 0x32, " /RTC");
        if (tlsContext.putShorteningConverts)
            strcat_s(buf, 0x32, "c");
        if (tlsContext.rtcStackVerify)
            strcat_s(buf, 0x32, "s");
        if (tlsContext.uninitChecks)
            strcat_s(buf, 0x32, "u");
    }
    if (RTC_GZFlag.value)
        strcat_s(buf, 0x32, " /GZ");
    LiPrint("%s\n", buf);
}

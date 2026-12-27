// build: /GS
#include "list.h"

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
    strcat_s(buf, 0x32, tls_0.field_dcf4 && !FWvmSafe.value ? "g" : "d");
    strcat_s(buf, 0x32, tls_0.field_dd08 ? "t" : "s");
    if (tls_0.field_dd04)
        strcat_s(buf, 0x32, "p");
    if (tls_0.field_dcf8)
        strcat_s(buf, 0x32, "y");
    if (tls_0.field_dcd4) {
        strcat_s(buf, 0x32, " /RTC");
        if (tls_0.field_dcd8)
            strcat_s(buf, 0x32, "c");
        if (tls_0.field_dcdc)
            strcat_s(buf, 0x32, "s");
        if (tls_0.field_dce0)
            strcat_s(buf, 0x32, "u");
    }
    if (RTC_GZFlag.value)
        strcat_s(buf, 0x32, " /GZ");
    LiPrint("%s\n", buf);
}

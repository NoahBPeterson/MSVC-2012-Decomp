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

extern char g_100176d0[];
extern char g_100176d4[];
extern char g_100284b4[];
extern char g_100284d0[];
extern char g_100284d4[];
extern char g_100284d8[];
extern char g_100284dc[];
extern char g_100284e0[];
extern char g_100284e4[];
extern char g_100284ec[];
extern char g_100284f0[];
extern char g_100284f4[];
extern char g_100284fc[];

// @ 0x101ce5d0 forced frame align pad
void LiDumpFuncOpts()
{
    char buf[0x32];
    LiStartComment();
    LiPrint(g_100284b4);
    strcpy_s(buf, 0x32, g_100176d0);
    strcat_s(buf, 0x32, tls_0.field_dcf4 && !FWvmSafe.value ? g_100284d0 : g_100284d4);
    strcat_s(buf, 0x32, tls_0.field_dd08 ? g_100284d8 : g_100176d4);
    if (tls_0.field_dd04)
        strcat_s(buf, 0x32, g_100284dc);
    if (tls_0.field_dcf8)
        strcat_s(buf, 0x32, g_100284e0);
    if (tls_0.field_dcd4) {
        strcat_s(buf, 0x32, g_100284e4);
        if (tls_0.field_dcd8)
            strcat_s(buf, 0x32, g_100284ec);
        if (tls_0.field_dcdc)
            strcat_s(buf, 0x32, g_100176d4);
        if (tls_0.field_dce0)
            strcat_s(buf, 0x32, g_100284f0);
    }
    if (RTC_GZFlag.value)
        strcat_s(buf, 0x32, g_100284f4);
    LiPrint(g_100284fc, buf);
}

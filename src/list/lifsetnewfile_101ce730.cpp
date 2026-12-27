// build: /Zc:wchar_t-
#include "list.h"
#include <wchar.h>

extern __declspec(thread) wchar_t *tls_9898;
extern __declspec(thread) wchar_t *tls_dcc4;
void __fastcall LiSetCurSource(wchar_t *name);
int __cdecl LiPrintW(const wchar_t *format, ...);

#pragma intrinsic(wcscmp)

// @ 0x101ce730 exact
unsigned char __fastcall LiFSetNewFile()
{
    if (tls_9898 && (tls_9898 == tls_dcc4 || wcscmp(tls_9898, tls_dcc4) == 0))
        return 0;

    if (tls_0.module->field_394 & 0x10)
        LiSetCurSource(tls_dcc4);
    tls_9898 = tls_dcc4;
    LiStartComment();
    LiPrintW(L" File %s", tls_dcc4);
    tls_0.column = 0;
    LiPrint(szNewline);
    return 1;
}

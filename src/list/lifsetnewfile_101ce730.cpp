// build: /Zc:wchar_t-
#include "list.h"
#include <wchar.h>
#include "context.h"

void __fastcall LiSetCurSource(wchar_t *name);
int __cdecl LiPrintW(const wchar_t *format, ...);

#pragma intrinsic(wcscmp)

// @ 0x101ce730 exact
unsigned char __fastcall LiFSetNewFile()
{
    if (tlsContext.tls_9898 && (tlsContext.tls_9898 == tlsContext.tls_dcc4 || wcscmp(tlsContext.tls_9898, tlsContext.tls_dcc4) == 0))
        return 0;

    if (((TagModule *)tlsContext.module)->field_394 & 0x10)
        LiSetCurSource(tlsContext.tls_dcc4);
    tlsContext.tls_9898 = tlsContext.tls_dcc4;
    LiStartComment();
    LiPrintW(L" File %s", tlsContext.tls_dcc4);
    tlsContext.column = 0;
    LiPrint(szNewline);
    return 1;
}

// build: ltcg /Zc:wchar_t-
#include <string.h>
#include "context.h"
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned, unsigned long, const wchar_t *, int, char *, int, const char *, int *);

// @ 0x100c6390 forced 0,2,4/1,3
char *IMetaMakePrettyName(const unsigned short *type, const unsigned short *method)
{
    int capacity = sizeof(tlsContext.nameBuffer);
    int used = WideCharToMultiByte(65001, 0, type, -1, tlsContext.nameBuffer, capacity, 0, 0);
    if (!used) {
        strcpy_s(tlsContext.nameBuffer, capacity, "UnknownType");
        used = sizeof("UnknownType");
    }
    tlsContext.nameBuffer[used - 1] = '.';
    capacity -= used;
    if (!WideCharToMultiByte(65001, 0, method, -1, &tlsContext.nameBuffer[used], capacity, 0, 0))
        strcpy_s(&tlsContext.nameBuffer[used], capacity, "UnknownMethod");
    return tlsContext.nameBuffer;
}

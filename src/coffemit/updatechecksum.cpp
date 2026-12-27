// build: /Zc:wchar_t-
#include "coffemit.h"
#include "context.h"

extern "C" __declspec(dllimport) unsigned __cdecl SigForPbCb(const unsigned char *, unsigned, unsigned);
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x100f6920 forced 0,2,3,4/1
void CoffUpdateChecksum(const unsigned char *data, unsigned length)
{
    if (tlsContext.makesChecksums != 1)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x79e);
    if (tlsContext.section)
        tlsContext.section->field_1c = SigForPbCb(data, length, tlsContext.section->field_1c);
}

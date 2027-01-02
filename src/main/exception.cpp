// Exception handling helpers.
#include <intrin.h>
#include "interlockedcounter.h"

struct _EXCEPTION_RECORD {
    unsigned long ExceptionCode;
    unsigned long ExceptionFlags;
    _EXCEPTION_RECORD *ExceptionRecord;
    void *ExceptionAddress;
    unsigned long NumberParameters;
    unsigned long ExceptionInformation[15];  // at +0x14
};
struct _EXCEPTION_POINTERS {
    _EXCEPTION_RECORD *ExceptionRecord;
    void *ContextRecord;
};
struct ModuleName {
    char pad[0xc];
    char *name;
};

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(
    unsigned int, unsigned long, char const *, int, unsigned short *, int);

extern InterlockedCounter<long> Nerrors;
void __fastcall DisplayExceptionInformation(unsigned long, _EXCEPTION_POINTERS *);

// @ 0x101d4570 exact
void __fastcall GetDllName(_EXCEPTION_POINTERS *ep, unsigned short *out)
{
    ModuleName *info = (ModuleName *)ep->ExceptionRecord->ExceptionInformation[0];
    char const *name = info->name;
    out[0x103] = 0;
    MultiByteToWideChar(0, 0, name, -1, out, 0x103);
}

// @ 0x101d4520 forced frame align pad
int __fastcall ExceptFilter(unsigned long code, _EXCEPTION_POINTERS *ep)
{
    InterlockedCounter<long> *counter = &Nerrors;
    if (code == 0x80000003 || code == 0xe06d5032)
        return 0;
    _InterlockedIncrement(&counter->value);
    DisplayExceptionInformation(code, ep);
    return 0;
}

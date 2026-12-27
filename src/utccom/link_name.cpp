// The COFF object's file name for a symbol, handed back as a new link-data buffer (utccom).
// build: ltcg /EHs-c- /GS
#include <excpt.h>
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int __fastcall ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
void __fastcall LtcgGetISymModuleName(unsigned __int64, void *);

// The allocator does not read its size: the whole-program link drops the argument at the call.
__declspec(noinline) void *CLinkData::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[6];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(CLinkData));
}

// The whole-program link must see the table of the interface, to leave SzRefForIsym the stdcall convention.
template void EmitTables<CC2>(void *);

// @ 0x10224c90 exact
long CC2::XCOFFObj::SzRefForIsym(unsigned long long isym, ILinkDataRO **name)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    __try {
        data->mode = 1;
        data->ExternalQueryInterface(&__uuidof(ILinkDataRO), (void **)name);
        LtcgGetISymModuleName(isym, data);
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}

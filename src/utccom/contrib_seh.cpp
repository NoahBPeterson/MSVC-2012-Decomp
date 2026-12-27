// build: /GS
// Two SEH-wrapped methods of utccom: where a contribution is written, and the section of an auxiliary symbol.
#include <excpt.h>
#include "coffobject.h"
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);

// @ 0x10199cb0 forced 0,2,6,1/3,4,5
long __stdcall CObjectContrib::XObjectContrib::VirtualAddress(unsigned long *out)
{
    CObjectContrib *self = OWNER(CObjectContrib, contribution);
    __try {
        *out = self->section->virtualAddress;
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

// @ 0x1019aba0 forced 0,2,6,1/3,4,5
long __stdcall CCOFFAuxSym::XCOFFAuxSym::ISection(int *out)
{
    CCOFFAuxSym *self = OWNER(CCOFFAuxSym, aux);
    __try {
        *out = self->record->section;
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
}

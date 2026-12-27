// build: /GS
#include <excpt.h>
#include "utccom.h"

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);

// The read-only interface passes everything on to the one that can also write. The pointer in a local gives the original's registers (this + 4 in ecx, the table in eax).
// The cold handlers all return E_ABORT after the shared filter accepts the exception.
#define FORWARD_SYMBOL(method, result) \
    __try { XCOFFSymRW *rw = &OWNER(CCOFFSym, symbolRO)->symbolRW; return rw->method(result); } \
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) { \
        return 0x80004004; \
    }

// @ 0x1018a470 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::CAuxSym(unsigned char *count)
{
    FORWARD_SYMBOL(CAuxSym, count)
}

// @ 0x10188750 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::ISection(int *section)
{
    FORWARD_SYMBOL(ISection, section)
}

// @ 0x1018f4d0 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::ISym(unsigned long *index)
{
    FORWARD_SYMBOL(ISym, index)
}

// @ 0x10187cc0 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::StorageClass(unsigned char *storage)
{
    FORWARD_SYMBOL(StorageClass, storage)
}

// @ 0x100f5b70 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::SzName(ILinkDataRO **name)
{
    FORWARD_SYMBOL(SzName, name)
}

// @ 0x10189db0 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::TkFile(unsigned __int64 *token)
{
    FORWARD_SYMBOL(TkFile, token)
}

// @ 0x1018a550 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::Type(unsigned short *type)
{
    FORWARD_SYMBOL(Type, type)
}

// @ 0x1018a230 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::Value(unsigned long *value)
{
    FORWARD_SYMBOL(Value, value)
}

// @ 0x1011e380 forced 0,4/1,2,3
long __stdcall CCOFFSym::XCOFFSymRO::EnumAuxSym(IEnumAuxSym **enumerator)
{
    FORWARD_SYMBOL(EnumAuxSym, enumerator)
}

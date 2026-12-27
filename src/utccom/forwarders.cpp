// Vtable-forwarding methods of the COM wrappers (utccom.obj).
#include "utccom.h"

// @ 0x10224a40 exact
unsigned long __stdcall CLinkError::XLinkError2::Release()
{
    return OWNER(CLinkError, error)->ExternalRelease();
}

// @ 0x10224a60 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames2::Reset()
{
    *(volatile int *)&OWNER(CEnumExternalFilenames, names2)->position = 0;
    return 0;
}

// @ 0x10224a80 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames::Reset()
{
    XEnumExternalFilenames2 *full = &OWNER(CEnumExternalFilenames, names)->names2;
    return full->Reset();
}

// @ 0x102242d0 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames::Clone(IEnumExternalFilenames **out)
{
    XEnumExternalFilenames2 *full = &OWNER(CEnumExternalFilenames, names)->names2;
    return full->Clone(out);
}

// @ 0x10224bb0 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames::Skip(unsigned long n)
{
    XEnumExternalFilenames2 *full = &OWNER(CEnumExternalFilenames, names)->names2;
    return full->Skip(n);
}

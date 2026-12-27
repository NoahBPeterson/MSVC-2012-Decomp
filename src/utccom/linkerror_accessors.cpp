// Accessors of XLinkError2 and XObjectContrib (utccom.obj).
#include "coffobject.h"
#include "utccom.h"

// @ 0x102243e0 exact
long __stdcall CLinkError::XLinkError2::DwInfo(unsigned long *out)
{
    if (!OWNER(CLinkError, error)->valid)
        return 0x80004005;
    *out = OWNER(CLinkError, error)->field_1c;
    return 0;
}

// @ 0x102247d0 exact
long __stdcall CLinkError::XLinkError2::Objtk1(unsigned long long *out)
{
    if (!OWNER(CLinkError, error)->valid)
        return 0x80004005;
    *out = OWNER(CLinkError, error)->address;
    return 0;
}

// @ 0x10224800 exact
long __stdcall CLinkError::XLinkError2::Objtk2(unsigned long long *out)
{
    if (!OWNER(CLinkError, error)->valid)
        return 0x80004005;
    *out = OWNER(CLinkError, error)->size;
    return 0;
}

// @ 0x102242a0 exact
long __stdcall CObjectContrib::XObjectContrib::Characteristics(unsigned long *out)
{
    *out = OWNER(CObjectContrib, contribution)->section->section->flags;
    return 0;
}

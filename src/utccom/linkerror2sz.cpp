#include "utccom.h"
extern "C" __declspec(dllimport) void __stdcall SysFreeString(unsigned short *s);
// The text of a linker error. E_FAIL when there is none.
// @ 0x101b43e0 forced 0,2,4,5,1,3
long __stdcall CLinkError::XLinkError2::Sz(unsigned short **text)
{
    CLinkError *error = OWNER(CLinkError, error);
    if (!error->valid)
        return 0x80004005;
    if (*text)
        SysFreeString(*text);
    *text = error->text;
    return 0;
}

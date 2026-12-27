#include "utccom.h"
extern "C" __declspec(dllimport) void __stdcall SysFreeString(unsigned short *s);
extern "C" __declspec(dllimport) unsigned short *__stdcall SysAllocString(const unsigned short *s);
// Keeps a link error with a copy of its text.
// @ 0x10194b60 exact
void CLinkError::Set(ErrorKind newKind, unsigned __int64 newAddress, unsigned __int64, unsigned short *newText, unsigned long)
{
    kind = newKind;
    address = newAddress;
    size = 0;
    SysFreeString(text);
    text = SysAllocString(newText);
    field_1c = 0;
    valid = 1;
}

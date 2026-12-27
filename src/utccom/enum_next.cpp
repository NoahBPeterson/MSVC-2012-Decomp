// The Next method of the external-filenames enumerator (utccom.obj).
// @ 0x102247b0 exact
#include "utccom.h"
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames::Next(
    unsigned long n, unsigned short **names, unsigned long *more)
{
    XEnumExternalFilenames2 *full = &OWNER(CEnumExternalFilenames, names)->names2;
    FilenameKind kind;                  // which nobody asks for here
    return full->Next(n, &kind, names, more);
}

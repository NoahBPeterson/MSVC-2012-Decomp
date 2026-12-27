// Enumeration helpers for external filenames.
#include "utccom.h"

// @ 0x10224b70 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames2::Skip(unsigned long n)
{
    CEnumExternalFilenames *files = OWNER(CEnumExternalFilenames, names2);
    while (n) {
        n--;
        if (files->position >= files->length)
            break;
        files->position += 2;           // the kind of the file, before its name
        while (files->buffer[files->position])
            files->position++;
        files->position++;
    }
    return 0;
}

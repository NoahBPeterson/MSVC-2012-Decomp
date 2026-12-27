#include <stddef.h>
#include "utccom.h"
extern "C" __declspec(dllimport) unsigned short *__stdcall SysAllocString(const unsigned short *);

// Each filename is preceded by a 32-bit kind in the UTF-16 buffer.
// @ 0x101acdf0 forced 0,2,10,11,12,3,4,6,7,8,9,1/5
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames2::Next(unsigned long count,
    FilenameKind *kind, unsigned short **name, unsigned long *fetched)
{
    CEnumExternalFilenames *files = OWNER(CEnumExternalFilenames, names2);
    if (!files->buffer)
        return 0x80004005;
    if (files->position >= files->length || !count) {
        *fetched = 0;
        return 0;
    }
    *name = SysAllocString(files->buffer + files->position + 2);
    if (!*name) {
        *fetched = 0;
        return 0x8007000e;
    }
    *kind = *(FilenameKind *)(files->buffer + files->position);
    *fetched = 1;
    files->position += 2;
    while (files->buffer[files->position])
        ++files->position;
    ++files->position;
    return 0;
}

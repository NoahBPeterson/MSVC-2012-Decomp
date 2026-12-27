// Creating a COMDAT virtual section (coffemit.obj).
#include "coffemit.h"

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<void *(__fastcall *)(unsigned), ValidateNoWorkerWrite> g_103e6fb4;

// @ 0x101b6570 exact
long __fastcall CoffCreateComdatSection(char* name, unsigned long a, unsigned char b, long c, int)
{
    tagCOFF_VIRTSECT* s = (tagCOFF_VIRTSECT*)g_103e6fb4.value(0x20);
    s->flags_14 |= 8;
    s->field_1c = 0;
    s->flags = a;
    s->byte_16 = (unsigned char)b;
    s->field_18 = c;
    s->name = name;
    unsigned r = g_103e6fdc->Append(s);
    s->index = r;
    return (long)r;
}

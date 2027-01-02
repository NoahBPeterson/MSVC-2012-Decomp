// Size-reduction recognizers for peepholes.
#include "tuple.h"

int __fastcall PpCanShortenTest(Tuple *, unsigned);

// The low 12 bits of a TupleType are its size; the compiler declares them as a bitfield.
struct TypeFields {
    unsigned short size : 12;
    unsigned short rest : 4;
};

// @ 0x10254130 exact
int __fastcall SmdShortenReplace(Tuple *t, int size)
{
    if (t->opcode == 0x2a4 && PpCanShortenTest(t, size))
        return 1;
    return 0;
}

// @ 0x10254070 exact
int __fastcall SmdInstrHiSignExtensionOfLo16(Tuple *t)
{
    if (t->opcode != 0x15b)
        return 0;
    TypeFields &s = *(TypeFields *)&t->src->type;
    TypeFields &d = *(TypeFields *)&t->type;
    return d.size > s.size && s.size == 2;
}

// @ 0x102540b0 exact
int __fastcall SmdInstrHiSignExtensionOfLo32(Tuple *t)
{
    if (t->opcode != 0x15b)
        return 0;
    TypeFields &s = *(TypeFields *)&t->src->type;
    TypeFields &d = *(TypeFields *)&t->type;
    return d.size > s.size && s.size == 4;
}

// @ 0x102540f0 exact
int __fastcall SmdInstrHiSignExtensionOfLo8(Tuple *t)
{
    if (t->opcode != 0x15b)
        return 0;
    TypeFields &s = *(TypeFields *)&t->src->type;
    TypeFields &d = *(TypeFields *)&t->type;
    return d.size > s.size && s.size == 1;
}

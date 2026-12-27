// build: /Zc:wchar_t-
// Records a value table symbol in one bit vector, and in a second one when it was in the first already.
#include "tuple.h"

struct tagBV;

struct tagSYM {
    char pad_0[0x20];
    unsigned long field_20;
};

extern __declspec(thread) void *tls_eabc;
extern __declspec(thread) void *tls_eac0;

void __declspec(noreturn) __fastcall assert(const unsigned short *text, int line);
unsigned char __fastcall SbvTestAndSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// @ 0x101a0110 forced 0,2,4,3/1; frame align pad; reg t139 esi
void __fastcall HshMarkAsConvertedFromSDSU(Tuple *t)
{
    if (t->kind != 2)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\hash.c", 0xe8);
    if (SbvTestAndSetBit((tagBV *)tls_eac0, t->sym->field_20))
        SbvSetBit((tagBV *)tls_eabc, t->sym->field_20);
}

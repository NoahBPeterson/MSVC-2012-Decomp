// Tracking whether a symbol is referenced by a variable's initializer.
#include "tuple.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(flags)

// The front end's record of a variable.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x17];
    unsigned field_3b_0 : 5;        // 0x3b
    unsigned storage : 4;
    unsigned : 23;
    char field_3f[0x1d];
    unsigned field_5c;
};
#pragma pack(pop)
struct tagSYM {
    tagSYM *field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned long number;           // 0x20
};
struct tagFUNC { tagSYMBOL *symbol; };

struct tagBV;
extern unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
extern void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
extern int __fastcall MscInterferesWithInitializers(Tuple *t);

// Nonzero for an indirect operand. The mask is kept in a local, or the test of it becomes a `test`.
static __forceinline int IndirectMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1016a340 forced 0,2,3,4,14,5,6,7,8,10,11,12,1,9/13; frame align pad
void __fastcall GoptTrackInitializerReferenced(tagFUNC *fn, Tuple *t)
{
    tagSYM *sym = IndirectMask(t) ? t->src->sym : t->sym;
    if (sym->kind != 7 && sym->kind != 8)
        return;
    if (fn->symbol->field_5c & 0x400000)
        return;
    tagSYMBOL *symbol = sym->base->symbol;
    if (!(Read_flags(symbol) & 0x4000) && (Read_flags(symbol) & 0x2000))
        return;
    if (symbol->storage != 1 && symbol->storage != 4)
        return;
    if (Read_flags(symbol) & 0x1000000)
        return;
    unsigned long number = sym->number;
    tagBV *referenced = tlsContext.tls_de7c;
    if (!SbvTestBit(referenced, number) && !MscInterferesWithInitializers(t))
        SbvSetBit(referenced, number);
}

// Copies a variable and its parts to another symbol table.
#include "symbol.h"
#include "tuple.h"
#include "context.h"
struct tagBV;
#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0x18]; int offset; char field_1c[0x26]; unsigned char field_42_0 : 5; unsigned char isSpilled : 1; };
#pragma pack(pop)
struct SYMPOOL { SYMPOOL *next; tagSYM *end; int field_8; tagSYM symbols[1]; };
struct tagBESYMTAB { char field_0[0x10]; SYMPOOL *pools; char field_14[0x2c]; tagBV *promoted; tagBV *field_44; tagBV *field_48; };
void SbvSetBit(tagBV *set, unsigned long bit);

unsigned char SbvTestBit(tagBV *set, unsigned long bit);
tagBESYMTAB *SymSwapSymtab(tagBESYMTAB *table);
tagSYM *SymAlloc(unsigned char kind);
// @ 0x101e6720 forced frame align pad
tagSYM *SymCopyToSymtab(tagSYM *sym, tagBESYMTAB *table)
{
    tagBESYMTAB *old = SymSwapSymtab(table);
    tagSYM *previous = 0;
    tagSYM *head;
    do {
        tagSYM *copy = SymAlloc(sym->kind);
        int number = copy->number_int;
        *copy = *sym;
        copy->number_int = number;
        if (!previous)
            head = copy;
        else
            previous->next = copy;
        copy->first = head;
        previous = copy;
        if (SbvTestBit(old->promoted, sym->number_int)) {
            CContext *state = &tlsContext;
            __assume(state != 0);
            SbvSetBit(state->symtab->promoted, copy->number_int);
        } else if (SbvTestBit(old->field_44, sym->number_int)) {
            SbvSetBit(tlsContext.symtab->field_44, copy->number_int);
            if (SbvTestBit(old->field_48, sym->number_int))
                SbvSetBit(tlsContext.symtab->field_48, copy->number_int);
        }
        sym = sym->next;
    } while (sym);
    tlsContext.symtab = old;
    return head;
}

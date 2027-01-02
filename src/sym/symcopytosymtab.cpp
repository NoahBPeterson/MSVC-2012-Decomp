// Copies a variable and its parts to another symbol table.
#include "sympool.h"
#include "besymtab.h"
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"
#include "context.h"
struct tagBV;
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
        if (SbvTestBit(old->frameKeys, sym->number_int)) {
            CContext *state = &tlsContext;
            __assume(state != 0);
            SbvSetBit(state->symtab->frameKeys, copy->number_int);
        } else if (SbvTestBit(old->globalKeys, sym->number_int)) {
            SbvSetBit(tlsContext.symtab->globalKeys, copy->number_int);
            if (SbvTestBit(old->staticSyms, sym->number_int))
                SbvSetBit(tlsContext.symtab->staticSyms, copy->number_int);
        }
        sym = sym->next;
    } while (sym);
    tlsContext.symtab = old;
    return head;
}

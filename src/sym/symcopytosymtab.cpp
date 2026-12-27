// Copies a variable and its parts to another symbol table.
#include "context.h"
struct tagBV;
#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0x18]; int offset; char field_1c[0x26]; unsigned char field_42_0 : 5; unsigned char isSpilled : 1; };
#pragma pack(pop)
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08
    unsigned char flags;            // 0x09
    unsigned char field_a;
    unsigned char field_b_0 : 4;
    unsigned char isSpilled : 1;
    tagSYM *first;                  // 0x0c
    tagSYM *next;                   // 0x10
    int field_14[3];
    int number;                     // 0x20
    int size;                       // 0x24
    int offset;                     // 0x28
    int home;                       // 0x2c
    unsigned char alignment;        // 0x30
    char field_31[0x33];
};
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
        int number = copy->number;
        *copy = *sym;
        copy->number = number;
        if (!previous)
            head = copy;
        else
            previous->next = copy;
        copy->first = head;
        previous = copy;
        if (SbvTestBit(old->promoted, sym->number)) {
            CContext *state = &tlsContext;
            __assume(state != 0);
            SbvSetBit(state->symtab->promoted, copy->number);
        } else if (SbvTestBit(old->field_44, sym->number)) {
            SbvSetBit(tlsContext.symtab->field_44, copy->number);
            if (SbvTestBit(old->field_48, sym->number))
                SbvSetBit(tlsContext.symtab->field_48, copy->number);
        }
        sym = sym->next;
    } while (sym);
    tlsContext.symtab = old;
    return head;
}

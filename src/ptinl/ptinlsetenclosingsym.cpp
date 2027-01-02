// Marks a symbol in the set and keeps only the outermost of any overlapping symbols of its group.
#include "symbol.h"
unsigned char SbvTestAndSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
// The end of a symbol: one past its last byte.
static __forceinline int SymEnd(tagSYM *sym)
{
    return sym->offset + sym->size;
}
// @ 0x10180c60 forced 0,16,1,15,2,14,3,4,6,7,8,9,5,10/11,12,13; frame align pad
void PtInlSetEnclosingSym(tagBV *bits, tagSYM *sym)
{
    if (SbvTestAndSetBit(bits, sym->number))
        return;
    for (tagSYM *p = sym->root; p; p = p->next) {
        if (sym == p)
            continue;
        int offset = sym->offset;
        if (offset <= p->offset && offset + sym->size >= SymEnd(p))
            SbvClrBit(bits, p->number);
        else if (SbvTestBit(bits, p->number)) {
            if (p->offset <= offset && SymEnd(p) >= offset + sym->size)
                SbvClrBit(bits, sym->number);
            else if (offset < SymEnd(p) && p->offset < offset + sym->size) {
                SbvClrBit(bits, sym->number);
                SbvClrBit(bits, p->number);
                SbvSetBit(bits, sym->root->number);
            }
        }
    }
}

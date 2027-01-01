// FgEliminateTailRecursions (fgopt.obj).
#include "func.h"
struct tagBLOCK;
struct tagFUNCInner {
    int field_0;
    tagBLOCK *block;              // 4
};

unsigned char __fastcall FgEliminateTailRecursionsInPredecessors(tagFUNC *f, tagBLOCK *b);

// @ 0x10189220 forced 0,1,2,4,5,3,6; reg t144 eax
unsigned char __fastcall FgEliminateTailRecursions(tagFUNC *f)
{
    if (f->hiddenParam_int == 0 && !(f->flagsE4 & 0x800) &&
        ((f->flagsE4 & 0x20) || !(f->flagsE4 & 0x800000)) &&
        !(f->flagsE4 & 0x4000000))
        return FgEliminateTailRecursionsInPredecessors(f, ((tagFUNCInner *)f->graph)->block);
    return 0;
}

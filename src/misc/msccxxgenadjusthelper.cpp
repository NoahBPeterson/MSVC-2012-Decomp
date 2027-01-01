// Builds the pointer adjustment of a C++ cast, or a plain copy when there is nothing to add.
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "symbol.h"
#include "accessors.h"
CHECKED_READ(def)
enum tagMEMPOOL { MP_0 };
void RdrSetUnionAccess(Tuple *);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
// @ 0x100b8600 forced 0,1,2,3,7,9,8,4,5,6; frame align pad
Tuple *MscCxxGenAdjustHelper(Tuple *src, Tuple *dst, unsigned long op, int adjust, Tuple *where)
{
    Tuple *result;
    if (!adjust) {
        RdrSetUnionAccess(src);
        if (src && In(src->kind, 6) && src->sym->def && In(dst->kind, 6) && dst->sym->def)
            result = Read_def(src->sym);
        else
            result = Tuple::MakeUnary(0x510, dst->type, dst, src, Tuple::InsertBefore, where);
    } else {
        Tuple *copy = Tuple::Copy(src, MP_0);
        RdrAddCvts(&copy, dst->type, &where);
        result = Tuple::MakeBinary(op, dst->type, dst, copy, Tuple::MakeIntConst(dst->type, adjust), Tuple::InsertBefore, where);
        RdrSetUnionAccess(result);
    }
    return result;
}

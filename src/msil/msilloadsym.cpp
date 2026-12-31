// Turns a loaded symbol into an extract of its own type and widens small integer values to four bytes.
#include "tuple.h"
enum tagMEMPOOL { MEMPOOL_DEFAULT };
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYBT_NONE };
enum TyFEAlign { TYFEA_NONE };
#pragma pack(push, 1)
struct tagRICH { char field_0[0x3b]; unsigned bits; };
#pragma pack(pop)
struct tagRICHREF { int field_0; tagRICH *rich; };
struct tagLOADSYM { unsigned type; int field_4; unsigned char field_8; unsigned char field_9; unsigned char flags; unsigned char field_b; tagRICHREF *ref; };
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
// @ 0x101fee20 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg _result$1 ecx
Tuple *MSILLoadSym(Tuple *link, Tuple *t, Tuple *where)
{
    Tuple::ChangeToExtract(t);
    t->type.bits = ((tagLOADSYM *)t->sym)->type;
    int kind = ((tagLOADSYM *)t->sym)->ref->rich->bits & 0x1f;
    if (kind == 0xc && kind == 0xc) {
        t->set_isGcPtrRef(1);
        ((tagLOADSYM *)t->sym)->flags |= 0x40;
    }
    Tuple *result = t;
    if (t->type.Size() < 4) {
        unsigned base = t->type.Base();
        if (base != 6 && base != 7) {
            Tuple *prev = where->prev;
            RdrAddCvts(&t, TupleType((TyBaseType)base, 4), &prev);
            result = Tuple::Copy(t, MEMPOOL_DEFAULT);
        }
    }
    result->prev = link;
    return result;
}

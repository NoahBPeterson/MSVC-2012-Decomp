// Whether the high bits of a leaf only repeat the sign of its low sixteen bits.
#include "tuple.h"
#pragma pack(push, 4)
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYPE_NONE };
enum TyFEAlign { ALIGN_NONE };
#pragma pack(pop)
struct tagSYM { char field_0[0x3a]; unsigned char field_3a : 1; unsigned char signExtended : 1; };
// @ 0x10142a60 forced 0,1,7,9,2,8,3,4,6,5; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
int SzoLeafHiSignExtensionOfLo16(Tuple *leaf)
{
    switch (leaf->kind) {
    case 1:
    case 2:
        return leaf->sym->signExtended;
    case 7: {
        __int64 number = leaf->number;
        return (short)number == Tuple::FixIval(leaf->number, TupleType((TyBaseType)1, leaf->type.Size(), (TyFEAlign)0));
    }
    }
    return 0;
}

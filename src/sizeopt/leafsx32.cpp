#include "tuple.h"

// Recognise a leaf that sign-extends the low 32 bits of its value.
// Init (0x1007da70) never reads its alignment argument.
enum TyBaseType { TySigned = 1 };
enum TyFEAlign { TyAlignDefault = 0 };

struct Sym {
    char field_0[0x3a];
    unsigned char field_3a;
};

// @ 0x101429f0 forced 0,1,7,9,2,8,3,4,6,5; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
int __fastcall SzoLeafHiSignExtensionOfLo32(Tuple *t)
{
    switch (t->kind) {
    case 1:
    case 2:
        return (((Sym *)t->sym)->field_3a >> 2) & 1;
    case 7:
        {
            int low = (int)t->value;
            return low == Tuple::FixIval(t->value, TupleType(TySigned, t->type.size(), TyAlignDefault));
        }
    }
    return 0;
}

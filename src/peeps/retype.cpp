// Retyping a temporary variable, SSA peepholes.
#include "fesymbol.h"
#include "symbol.h"
#include "tuple.h"




extern Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int);

// @ 0x1019bfa0 exact
void __fastcall PpRetypeTmpVar(Tuple *t, TupleType type)
{
    tagSYMBOL *old = ((tagSYM *)t->field_24)->sym;
    int f44 = old->field_44;
    int f3c = old->field_3c_int;
    int f38 = old->field_38;
    int f40 = old->field_40_int;
    int f48 = old->field_48;
    SzoRetypeLeaf(t, type, 0);
    tagSYMBOL *now = ((tagSYM *)t->field_24)->sym;
    now->field_38 = f38;
    now->field_3c_int = f3c;
    now->field_44 = f44;
    now->field_40_int = f40;
    now->field_48 = f48;
}

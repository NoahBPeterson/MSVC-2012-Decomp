// Retyping a temporary variable, SSA peepholes.
#include "symbol.h"
#include "tuple.h"


struct tagSYMBOL {
    char pad_0[0x38];
    int field_38;                                   // 0x38
    int field_3c;                                   // 0x3c
    int field_40;                                   // 0x40
    int field_44;                                   // 0x44
    int field_48;                                   // 0x48
};


extern Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int);

// @ 0x1019bfa0 exact
void __fastcall PpRetypeTmpVar(Tuple *t, TupleType type)
{
    tagSYMBOL *old = ((tagSYM *)t->field_24)->sym;
    int f44 = old->field_44;
    int f3c = old->field_3c;
    int f38 = old->field_38;
    int f40 = old->field_40;
    int f48 = old->field_48;
    SzoRetypeLeaf(t, type, 0);
    tagSYMBOL *now = ((tagSYM *)t->field_24)->sym;
    now->field_38 = f38;
    now->field_3c = f3c;
    now->field_44 = f44;
    now->field_40 = f40;
    now->field_48 = f48;
}

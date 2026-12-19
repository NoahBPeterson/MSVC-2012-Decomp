// optimize.obj: turning a double constant into a single one.

struct s_realt {
    unsigned field_0;               // 0x00
    unsigned field_4;               // 0x04
    unsigned field_8;               // 0x08
};

class Tuple {
public:
    char field_0[0x10];
    unsigned typeWord;              // 0x10: the TupleType word
    char field_14[0x10];            // 0x14..0x23
    s_realt realValue;              // 0x24: the 12-byte real constant
};

unsigned char __fastcall OptDoubleConstCanMakeSingle(Tuple *t, s_realt *real);
extern unsigned g_103e81fc;         // the TupleType word of the single-precision type

// When the double constant fits a single, store the rounded real and the single type in the tuple.
// @ 0x100f7080 open 96% frame: with the original's block order forced (layout 0,1,3,2) the only difference left is
// the saves of esi and edi: the original pushes both in the prologue and the early exit pops all three saved
// registers; this build pushes them lazily at the top of the success path, which then runs its own epilogue. The
// same delay is open in NColRemovePlaceholders (0x1018a510), GdfRemoveArtificialAssigns and
// ItfAddBvToPasBvPairs. Everything else, including the movsd x3 struct copy, matches.
int __fastcall OptDoubleConstMakeSingle(Tuple *t)
{
    s_realt real;
    if (!OptDoubleConstCanMakeSingle(t, &real))
        return 0;
    t->realValue = real;
    t->typeWord = g_103e81fc;
    return 1;
}

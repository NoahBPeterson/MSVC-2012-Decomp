// cap.obj: the conditional-attribute promotion pass.
#include "tuple.h"



struct Sym {
    char pad_0[0x18];
    Tuple *def;                                        // +0x18
};


// @ 0x102230c0 forced frame align pad; reg s11 ecx
Tuple *CapChangeSDSUtoSDMU(Tuple *t)
{
    Tuple::ChangeSDSUtoSDMU(t);
    if (t->kind != 0xc) {
        Tuple *dst = t->dst;
        Tuple *tmp = Tuple::MakeTmpReg(dst->type);
        Tuple::MakeUnary(0x510, dst->type, dst, tmp, &Tuple::InsertAfter, t);
        Tuple::ReplaceDst(t, dst, tmp);
        tmp->first->def = t;
    }
    return t->dst;
}

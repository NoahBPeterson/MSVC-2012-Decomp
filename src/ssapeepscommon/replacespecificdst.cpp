#include "tuple.h"
struct tagSYM;


struct Field10 { char pad[0x10]; int field_10; };
struct SymLike {
    char pad[0xc];
    Field10 *field_c;
    char pad2[8];
    Tuple *field_18;                // 0x18
};

void __fastcall SymSetSyDef(tagSYM *, Tuple *);

// Keeping the kind mask in a local and returning it by value keeps the full-width
// `and eax, 6` instead of the narrower `test al, 6`.
static __forceinline int RegKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x1019e550 forced 0,1,2,3,4,5,7,6
void __fastcall PpSsaTupReplaceSpecificDst(Tuple *a, Tuple *b, Tuple *t)
{
    if (t->flag_1c & 0x40)
        Tuple::UnlinkDst(t->udLink, t);
    Tuple::ReplaceDst(a, b, t);
    t->udLink = a;
    if (RegKindMask(t)) {
        SymLike *sym = (SymLike *)t->field_24_ptr;
        if (sym->field_18) {
            if (!sym->field_c->field_10)
                sym->field_18 = a;
            else
                SymSetSyDef((tagSYM *)sym, a);
        }
    }
}

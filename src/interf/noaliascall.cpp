// Interference of calls and restrict dereferences through pointer arguments.
#include "internal.h"
#include "context.h"

struct ItfArgInfo {
    char pad_0[0xb];
    unsigned char field_b;
    char pad_c[0xc];
    int field_18;
};
struct GlobalNode {
    GlobalNode *next;
    tagSYM *item;
};

unsigned __fastcall IndirPasAux(tagSYM *item, tagBV *bv, unsigned arg, tagBLOCK *block, int *out);
unsigned __fastcall ItfIntrinArgInterf(Tuple *t, tagBV *bv, unsigned arg, tagBLOCK *block);

// @ 0x101ac550 exact
void __fastcall ItfAddRestrictUserVarDerefSideEffectBarrier(Tuple *t, tagBV *bv, unsigned arg, tagBLOCK *block)
{
    // The slot of the second field is what IndirPasAux gets; the frame is 4 bytes bigger than one int would need.
    struct { int a, b; } out;
    for (GlobalNode *e = tlsContext.tls_ebe8; e; e = e->next) {
        if (e->item->byte_8 != 4) {
            unsigned pas = IndirPasAux(e->item, bv, arg, block, &out.b);
            Tuple::AppendDstSymSet(t, pas);
            Tuple::AppendSrcSymSet(t, pas);
        }
    }
}

// @ 0x101a06d0 forced 0,6,1,5,2,3,4,7; frame align pad
void __fastcall ItfBuildNoAliasCallInterf(Tuple *t, tagBV *bv, unsigned arg, tagBLOCK *block)
{
    for (Tuple *s = t->src; s; s = s->next) {
        if ((1 << s->kind) & 6) {
            ItfArgInfo *info = (ItfArgInfo *)s->field_24;
            if (info->field_18 && (info->field_b & 0x20)) {
                unsigned pas = ItfIntrinArgInterf(s, bv, arg, block);
                Tuple::AppendDstSymSet(t, pas);
                Tuple::AppendSrcSymSet(t, pas);
            }
        }
    }
}

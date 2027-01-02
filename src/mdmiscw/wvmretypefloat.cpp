// MSIL has only the double versions of the mathematical intrinsics.
#include "fleet/mdmiscw_wvm.h"

extern const TupleType g_103fa148, g_103fa14c;       // double and float
void SymSetSyDef(tagSYM *sym, Tuple *def);

// @ 0x101f8640 forced frame align pad; reg intrinsic ecx
Tuple *WvmRetypeSingleFloatAsDouble(Tuple *t)
{
    unsigned short intrinsic;
    switch (t->intrinsic) {
    case 0x10: intrinsic = 0x11; break;
    case 0x17: intrinsic = 0x18; break;
    case 0x60: intrinsic = 0x61; break;
    case 0x64: intrinsic = 0x65; break;
    case 0x68: intrinsic = 0x69; break;
    case 0x6a: intrinsic = 0x6b; break;
    case 0x6e: intrinsic = 0x6f; break;
    case 0x72: intrinsic = 0x73; break;
    case 0x7e: intrinsic = 0x7f; break;
    case 0x80: intrinsic = 0x81; break;
    case 0x82: intrinsic = 0x83; break;
    case 0x84: intrinsic = 0x85; break;
    case 0xe6: intrinsic = 0x5d; break;
    case 0xe7: intrinsic = 0xc3; break;
    case 0xe8: intrinsic = 0xc4; break;
    case 0x150: intrinsic = 0xae; break;
    default: __assume(0); // The one caller tests for these.
    }
    t->intrinsic = intrinsic;
    t->type = g_103fa148;
    for (Tuple *src = t->src; src; src = src->next) {
        Tuple *def = src->sym->def;
        Tuple *wide = Tuple::MakeTmpUnary(OP_CONVERT, g_103fa148, def->src, Tuple::InsertBefore, def);
        Tuple::ReplaceSrc(def, def->src, wide->dst);
        def->type = g_103fa148;
        def->dst->type = g_103fa148;
        src->type = g_103fa148;
        tagSYM *sym = src->sym;
        sym->type = g_103fa148;
        sym->size = 8;
    }
    Tuple *dst = t->dst;
    if (dst) {
        Tuple *result = Tuple::MakeTmpReg(g_103fa148);
        Tuple *narrow = Tuple::MakeUnary(OP_CONVERT, g_103fa14c, dst, result, Tuple::InsertBefore, t);
        Tuple::Unlink(narrow);
        if (!t->next) {
            narrow->next = 0;
            t->next = narrow;
            narrow->prev = t;
        } else
            Tuple::InsertAfter(t, narrow);
        if (IsSymOrReg(dst) && DefOf(dst->sym)) {
            if (!dst->sym->owner_sym->field_10)
                dst->sym->def = narrow;
            else
                SymSetSyDef(dst->sym, narrow);
        }
        Tuple::ReplaceDst(t, dst, result);
        result->sym->def = t;
        return narrow;
    }
    return t;
}

// @ 0x1017d4f0 forced 0,3,4,5,24,25,1,2,8,19,10,21,12,32,13,17,6,7,33,11,20~,14,16~,15,26,27,28,9,18~,22,23,29/30,31; counts entry=1000 fill L7#1=1/1000 L13#1=3/1 L20#4=1000/1; speed off
// Whether the source tree of a tuple is safe to hoist: no calls or side
// effects, no volatile reads, and at most one local read.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(definition)

// Kinds as the compares in the original show them; the 2005 source names them
// TK_REG, TK_SYM, TK_CALL and SK_TMP/SK_AUTO/SK_PARAM/SK_TA.
enum TupleKind { TK_REG = 1, TK_SYM = 2, TK_CALL = 0xe, TK_CALL2 = 0x12 };
enum SymKind { SK_TMP = 5, SK_AUTO = 4, SK_PARAM = 3, SK_TA = 6 };

// A symbol as this code reads it: its kind at +8 and its defining tuple at +0x18.
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0xf];
    Tuple *definition;
};

int __fastcall PtInlCodeMotionCandTree(Tuple *t, unsigned long *seen)
{
    Tuple *l;
    if (t->kind == TK_CALL || t->kind == TK_CALL2)
        return 0;
    if (Tuple::QuerySideEffectHelper(t, 1) != 0)
        return 0;
    for (l = t->src; l != 0; l = l->next) {
        if (l->kind == TK_REG && l->reg != 0 && l->reg->kind == 1)
            return 0;
        if (((1 << l->kind) & 6) != 0 && Read_definition(l->sym) != 0
            && PtInlCodeMotionCandTree(Read_definition(l->sym), seen) == 0)
            return 0;
        if (((1 << l->kind) & 0x60) != 0 && l->src != 0 && l->src->kind == TK_SYM) {
            tagSYM *s = l->src->sym;
            if (s->kind == SK_TMP || s->kind == SK_AUTO || s->kind == SK_PARAM || s->kind == SK_TA)
                return 0;
        }
        if (l->kind == TK_SYM) {
            tagSYM *s = l->sym;
            if (s->kind == SK_TMP || s->kind == SK_AUTO || s->kind == SK_PARAM || s->kind == SK_TA) {
                unsigned long prev = (*seen)++;
                if (prev > 0)
                    return 0;
            }
        }
    }
    return 1;
}

// Legality of folding a single-use copy (globopt.obj).
#include "tuple.h"
#include "context.h"
struct tagSYM;


struct tagSYM {
    char field_0[0x30];
    Tuple *field_30;
};

Tuple *__fastcall GoptSummarizeExpression(Tuple *, unsigned char, unsigned char, unsigned char *);
Tuple *__fastcall GoptFindTreeTop(Tuple *);
int __fastcall ItfMovableInRange(Tuple *, Tuple *, Tuple *);
unsigned char __fastcall GoptWvmCanCopyProp(Tuple *, Tuple *);
unsigned char __fastcall GoptWvmCanCopyPropInto(Tuple *, Tuple *);
unsigned char __fastcall GoptWvmCanCopyPropValue(tagSYM *, tagSYM *, Tuple *);

// @ 0x1009b880 forced 0,2,3,5,6,7,8,9,14,15,4,1/10,11,12,13; frame align pad; prio result first
unsigned char __fastcall GoptSingleUseCopyPropLegal(Tuple *def, Tuple *use, tagSYM *sym)
{
    unsigned char out1 = 0;
    unsigned char out2 = 0;
    unsigned char kind = use->kind;
    if (kind == 0x10)
        return 0;
    bool same = (def->field_2c == use->field_2c);
    Tuple *sum1 = GoptSummarizeExpression(def, 0, same, &out1);
    if (!sum1)
        return 0;
    Tuple *top = GoptFindTreeTop(use);
    Tuple *sum2 = GoptSummarizeExpression(top, 1, 1, &out2);
    if (!sum2) {
        Tuple::Free(sum1);
        return 0;
    }
    Tuple *src = Tuple::FindSrcSym(sum2, sym);
    Tuple::RemoveSrc(sum2, src);
    unsigned char result = 0;
    if (ItfMovableInRange(sum2, sum2, sum1)) {
        Tuple *next = def->next;
        if (next == use || ItfMovableInRange(next, use->prev, sum1))
            result = 1;
    }
    Tuple::Free(sum2);
    Tuple::Free(sum1);
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->managed) {
        Tuple *ss = Tuple::FindSrcSym(use, sym);
        if (!GoptWvmCanCopyProp(use, def) ||
            !GoptWvmCanCopyPropValue((tagSYM *)ss->sym, sym, def->src) ||
            !GoptWvmCanCopyPropInto(use, def->src))
            result = 0;
    }
    return result;
}

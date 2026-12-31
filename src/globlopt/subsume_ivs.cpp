// Replaces an outer loop's counter that an inner loop's counter already runs through.
#include "tuple.h"
#include "context.h"
struct tagFUNC;
struct tagLOOP;
struct tagGOPTLIST;
struct tagSYM {
    char field_0[0x60];
    tagGOPTLIST *uses;          // 0x60
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *nested;            // 0x4
    char field_8[0x20];
    Tuple *count;               // 0x28
    char field_2c[4];
    Tuple *subsumeInfo;         // 0x30
};
enum { KIND_INTCONST = 7 };

tagGOPTLIST *LoptFindCandidates(tagLOOP *loop, int which);
Tuple *LoptGetCandidate();
Tuple *LoptGetSubsumeInfo(Tuple *leaf, tagLOOP *loop);
Tuple *LoptFindIncrementAddSub(tagSYM *sym);
Tuple *LoptGetRegionConstantValue(Tuple *leaf, tagLOOP *loop);
tagGOPTLIST *GoptListRemove(tagGOPTLIST *list, void *item);
void GoptRehashLexicalHelper(Tuple *t, unsigned char, unsigned char, unsigned char, unsigned char);

// @ 0x1015b9e0 forced 0,1,6,2,5,3,4,7,8,9,10,11,12,13,14; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; speed off; counts entry=1000 fill; reg _innerStep$1#1 edx
void LoptSubsumeInductionVariables(tagLOOP *loop, tagFUNC *)
{
    for (tagLOOP *inner = loop->nested; inner; inner = inner->next) {
        if (!inner->subsumeInfo)
            continue;
        tlsContext.tls_ddc0 = 0;
        tlsContext.tls_ddc4 = 0;
        tlsContext.tls_ddc8 = 0;
        tlsContext.tls_ddcc = 0;
        ((int &)tlsContext.tls_ddd0) = -1;
        ((int &)tlsContext.tls_ddd4) = -1;
        LoptFindCandidates(inner, 5);
        while (Tuple *cand = LoptGetCandidate()) {
            Tuple *counter = cand->dst;
            Tuple *info = LoptGetSubsumeInfo(counter, inner);
            tagSYM *sym = cand->src->sym;
            Tuple *inc = LoptFindIncrementAddSub(sym);
            if (!inc || info->opcode != inc->opcode)
                continue;
            Tuple *innerStep = info->src->next;
            Tuple *step = LoptGetRegionConstantValue(inc->src->next, loop);
            if (innerStep->kind != KIND_INTCONST || step->kind != KIND_INTCONST || inner->count->kind != KIND_INTCONST)
                continue;
            if (inner->count->value * innerStep->value != step->value)
                continue;
            Tuple *use = inc->next;
            Tuple::ReplaceSrc(use, use->src, counter);
            sym->uses = GoptListRemove(sym->uses, inc);
            Tuple::Remove(inc, 0);
            GoptRehashLexicalHelper(use, 0, 0, 0, 0);
        }
    }
}

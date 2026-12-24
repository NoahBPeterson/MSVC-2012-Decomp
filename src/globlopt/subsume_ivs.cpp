// Replaces an outer loop's counter that an inner loop's counter already runs through.
struct tagFUNC;
struct tagLOOP;
struct tagGOPTLIST;
struct tagSYM {
    char field_0[0x60];
    tagGOPTLIST *uses;          // 0x60
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;         // 0xc
    char field_d[0x17];
    tagSYM *sym;                // 0x24
    __int64 value;              // 0x28, of a constant
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34
    static Tuple *ReplaceSrc(Tuple *t, Tuple *src, Tuple *by);
    static void Remove(Tuple *t, int);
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

// The optimiser's work lists of one thread.
extern __declspec(thread) tagGOPTLIST *tls_ddc0;
extern __declspec(thread) tagGOPTLIST *tls_ddc4;
extern __declspec(thread) tagGOPTLIST *tls_ddc8;
extern __declspec(thread) tagGOPTLIST *tls_ddcc;
extern __declspec(thread) int tls_ddd0;
extern __declspec(thread) int tls_ddd4;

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
        tls_ddc0 = 0;
        tls_ddc4 = 0;
        tls_ddc8 = 0;
        tls_ddcc = 0;
        tls_ddd0 = -1;
        tls_ddd4 = -1;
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

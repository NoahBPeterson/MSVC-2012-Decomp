class Tuple;
struct tagBLOCKLIST;
struct BottomUpInfo {
    int field_0[3];
    int count;
    int field_10[4];
};
#pragma pack(push, 1)
struct Summary {
    char field_0[0x9a];
    BottomUpInfo *info;
};
#pragma pack(pop)
struct tagSYMBOL {
    char field_0[0x58];
    Summary *summary;
};
struct tagFUNC { tagSYMBOL *symbol; };
struct tagBV {
    unsigned field_0;
    unsigned char pool;
};
enum tagMEMPOOL { InlinePool = 9 };
extern __declspec(thread) int tls_1073c;
char *getmem(unsigned, unsigned);
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvFree(tagBV *);
void FgWeightFlowGraph(tagFUNC *);
void PtInlBUParamInfo(tagFUNC *, tagBLOCKLIST *, tagBV *, tagBV *);
void PtInlMakeInlineeCopy(tagFUNC *, Tuple **, Tuple **, tagBV *, tagBV *);
void InlCollectInfo(tagFUNC *);
void PtInlRestoreOrigFunc(tagFUNC *, Tuple *, Tuple *);

// @ 0x10180040 forced frame align pad
void PtInlCollectBUInfo(tagFUNC *func, tagBLOCKLIST *blocks, int count)
{
    Summary *summary = func->symbol->summary;
    summary->info = (BottomUpInfo *)getmem(18, sizeof(BottomUpInfo));
    func->symbol->summary->info->count = count;
    tagBV *params = BvAllocPbv(InlinePool);
    params->pool = InlinePool;
    tagBV *locals = BvAllocPbv(InlinePool);
    locals->pool = InlinePool;
    if (!tls_1073c)
        FgWeightFlowGraph(func);
    PtInlBUParamInfo(func, blocks, params, locals);
    // Narrow the lifetime of the outputs so they reuse the input slots.
    {
        Tuple *first, *last;
        PtInlMakeInlineeCopy(func, &first, &last, params, locals);
        InlCollectInfo(func);
        PtInlRestoreOrigFunc(func, first, last);
    }
    SbvFree(params);
    SbvFree(locals);
}

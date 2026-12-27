// Builds the flow graph of a function and keeps only the remainder that partial inlining leaves behind.
#include "tuple.h"
#include "context.h"
struct tagBV { int field_0; unsigned char pool; };
struct tagARC { tagARC *nextOut; tagARC *nextIn; tagBLOCK *source; tagBLOCK *sink; };
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    int field_10, field_14;
    unsigned flags;
    Tuple *marker;
    Tuple *last;
    int field_24, field_28;
    tagBV *field_2c, *field_30, *field_34;
    int field_38;
    tagBV *field_3c, *field_40, *field_44, *field_48;
    char field_4c[0x50];
    tagBV *field_9c;
    char field_a0[8];
    tagBV *field_a8;
    char field_ac[0xc];
    int number;
    int field_bc;
    short field_c0;
};
class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
    void set_ipPtlInlineeNoReturn(bool on);
};
struct tagFLOWGRAPH { tagBLOCK *first, *last; };
struct tagFUNC { tagSYMBOL *symbol; int field_4; tagFLOWGRAPH *graph; char field_c[0x3c]; int field_48; };
struct tagBLOCKLIST;
struct tagGRAPH;
#pragma pack(push, 1)
struct tagFUNCINFO { char field_0[0x40]; tagBV *shape; char field_44[0xc]; BottomUpInformation bottomUp; };
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char storage;
    char field_35[6];
    unsigned bits;
    char field_3f[0x19];
    tagFUNCINFO *info;
};
#pragma pack(pop)
struct tagFUNCX : tagFUNC { char field_4c[0x98]; unsigned flags_e4; };
void FgBuildFlowGraphMinimal(tagFUNC *, bool);
void InlCollectInfo(tagFUNC *);
int PtInlRemoveExitGotos(tagFUNC *);
void FgRemoveDuplicateArcs(tagFUNC *);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
void LgFindReachableGraph(tagFLOWGRAPH *);
void GrInitUnvisited(tagGRAPH *);
void GrInitUnvisited2(tagGRAPH *);
void PogoInlineDecodeAllEntries(tagFUNC *, tagBLOCKLIST **, unsigned long *);
void PtInlEncodeDecodeShape(tagFUNC *, tagBLOCKLIST **, unsigned long *);
unsigned char FbvTestBit(tagBV *, unsigned long);
void PtInlDoInlineeClosure(tagFUNC *, tagBLOCK *);
void PtInlDoRemainderClosure(tagFUNC *, tagBLOCKLIST *);
void PtInlFinishRemainder(tagFUNC *, tagBLOCKLIST *, unsigned long);
void LgFreeReachInfoGraph(tagFLOWGRAPH *);
void PtInlReplaceExitGotos(tagFUNC *);
int MscCheckNoReturnBlock(tagBLOCK *);
void FgFreeExistingGraph(tagFUNC *);
#include "accessors.h"
CHECKED_READ(info)
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
// True for a function whose own information says that it never returns.
static __forceinline bool KnownNoReturn(tagSYMBOL *sym)
{
    return (sym->flags & 0x80) || sym->storage == 4 && (sym->bits & 0x8000) && Read_info(sym)->bottomUp.get_ipIsNoReturn();
}
// @ 0x1017cf70 forced 0,2,4,11,10,12,14,15,16,17,18,19,21,23,24,3,13,20/1,5,6,7,8,9,22; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?set_ipPtlInlineeNoReturn@BottomUpInformation@@QAEX_N@Z dead=1
tagFUNC *PtInlGetRemainder(tagFUNC *func)
{
    tagBLOCKLIST *entries = 0;
    unsigned long count = 0;
    FgBuildFlowGraphMinimal(func, false);
    InlCollectInfo(func);
    if (!func->symbol->info->shape->field_0 && !State()->profileMode)
        return func;
    int removed = PtInlRemoveExitGotos(func);
    if (removed)
        FgBuildFlowGraphMinimal(func, false);
    FgRemoveDuplicateArcs(func);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    LgFindReachableGraph(func->graph);
    GrInitUnvisited((tagGRAPH *)func->graph);
    GrInitUnvisited2((tagGRAPH *)func->graph);
    if (State()->profileMode == 2) {
        PogoInlineDecodeAllEntries(func, &entries, &count);
        for (tagBLOCK *block = func->graph->first; block; block = block->next)
            if (FbvTestBit(block->field_a8, func->graph->first->number))
                block->flags |= 1;
    } else {
        PtInlEncodeDecodeShape(func, &entries, &count);
        PtInlDoInlineeClosure(func, func->graph->first);
    }
    PtInlDoRemainderClosure(func, entries);
    PtInlFinishRemainder(func, entries, count);
    LgFreeReachInfoGraph(func->graph);
    if (removed)
        PtInlReplaceExitGotos(func);
    if ((((tagFUNCX *)func)->flags_e4 & 0x80000) ||
        !KnownNoReturn(func->symbol)) {
        if (removed)
            FgBuildFlowGraphMinimal(func, false);
        if (MscCheckNoReturnBlock(func->graph->last))
            func->symbol->info->bottomUp.set_ipPtlInlineeNoReturn(true);
    }
    FgFreeExistingGraph(func);
    return func;
}

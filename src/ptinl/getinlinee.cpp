// PtInlGetInlinee (ptinl.obj): prepares a function for being inlined partially.
#include "func.h"
#include "block.h"
#include "bitvector.h"
#include "context.h"
#include "fesymbol.h"

class Tuple;
struct tagMOD;

// A symbol of the compiler's own tables.
#pragma pack(push, 1)
struct tagSYMBOL;
struct InlineData {
    char field_0[0x40];
    struct tagBV *field_40;                       // 0x40
};

#pragma pack(pop)

struct tagBLOCKLIST {
    int key;                                     // 0x00
    tagBLOCKLIST *next;                          // 0x04
    int field_8;                                 // 0x08
};

struct tagGRAPH;



void __fastcall WpaGenConstParamInfoUse(tagFUNC *func);
int __fastcall PtInlRemoveExitGotos(tagFUNC *func);
void __fastcall FgBuildFlowGraphMinimal(tagFUNC *func, bool);
void __fastcall FgRemoveDuplicateArcs(tagFUNC *func);
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *symbol, int number);
void __fastcall LgFindReachableGraph(tagFLOWGRAPH *graph);
void __fastcall GrInitUnvisited(tagGRAPH *graph);
void __fastcall GrInitUnvisited2(tagGRAPH *graph);
void __fastcall PtInlEncodeDecodeShape(tagFUNC *func, tagBLOCKLIST **entries, unsigned long *shape);
void __fastcall PogoInlineDecodeAllEntries(tagFUNC *func, tagBLOCKLIST **entries, unsigned long *shape);
void __fastcall PtInlDoInlineeClosure(tagFUNC *func, tagBLOCK *block);
void __fastcall PtInlDoRemainderClosure(tagFUNC *func, tagBLOCKLIST *entries);
void __fastcall PtInlFinishInlinee(tagFUNC *func, tagBLOCKLIST *entries, unsigned long shape, Tuple *t);
void __fastcall LgFreeReachInfoGraph(tagFLOWGRAPH *graph);
void __fastcall FgFreeExistingGraph(tagFUNC *func);
void __fastcall PtInlReplaceExitGotos(tagFUNC *func);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);

// The context is reached through a pointer, which the assumption keeps in a register of its own.
static __forceinline CContext *Context()
{
    CContext *context = &tlsContext;
    __assume(context != 0);
    return context;
}

// @ 0x1017e1c0 forced 0,2,9,11,13,14,12/1,3,4,5,6,7,8,10; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; frame align pad; order 0 4 < 10
tagFUNC *__fastcall PtInlGetInlinee(tagFUNC *func, Tuple *t)
{
    tagBV *bits = ((InlineData *)func->symbol->field_58_callgraphnode)->field_40;
    tagBLOCKLIST *entries = 0;
    unsigned long shape = 0;
    if (bits->head == 0 && Context()->profileMode == 0)
        return func;
    tagFUNC *saved = tlsContext.func;
    tlsContext.func = func;
    WpaGenConstParamInfoUse(func);
    int removed = PtInlRemoveExitGotos(func);
    FgBuildFlowGraphMinimal(func, false);
    FgRemoveDuplicateArcs(func);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    LgFindReachableGraph(func->graph);
    GrInitUnvisited((tagGRAPH *)func->graph);
    GrInitUnvisited2((tagGRAPH *)func->graph);
    if (tlsContext.profileMode == 2) {
        PogoInlineDecodeAllEntries(func, &entries, &shape);
        for (tagBLOCK *block = func->graph->first; block; block = block->next)
            if (FbvTestBit(block->field_a8, func->graph->first->number_u))
                block->flags |= 1;
    } else {
        PtInlEncodeDecodeShape(func, &entries, &shape);
        PtInlDoInlineeClosure(func, func->graph->first);
    }
    PtInlDoRemainderClosure(func, entries);
    PtInlFinishInlinee(func, entries, shape, t);
    LgFreeReachInfoGraph(func->graph);
    FgFreeExistingGraph(func);
    if (removed)
        PtInlReplaceExitGotos(func);
    tlsContext.func = saved;
    return func;
}

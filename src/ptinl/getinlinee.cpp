// PtInlGetInlinee (ptinl.obj): prepares a function for being inlined partially.

class Tuple;
struct tagMOD;
struct tagFUNC;

// A symbol of the compiler's own tables.
#pragma pack(push, 1)
struct tagSYMBOL;
struct InlineData {
    char field_0[0x40];
    struct tagBV *field_40;                       // 0x40
};

struct tagSYMBOL {
    tagSYMBOL *nextL2;                           // 0x00
    char *name;                                  // 0x04
    tagMOD *module;                              // 0x08
    char pad_c[0x14];
    unsigned long field_20;                      // 0x20
    char pad_24[0x10];
    unsigned char field_34;                      // 0x34
    char pad_35[6];
    unsigned field_3b;                           // 0x3b (unaligned)
    char pad_3f[0x15];
    tagSYMBOL *field_54;                         // 0x54
    InlineData *inlineData;                      // 0x58
    char pad_5c[0x36];
    tagSYMBOL *field_92;                         // 0x92
    tagSYMBOL *field_96;                         // 0x96
};
#pragma pack(pop)

struct tagBV {
    void *head;                                  // 0x00
    signed char pool;                            // 0x04
};

struct tagBLOCKLIST {
    int key;                                     // 0x00
    tagBLOCKLIST *next;                          // 0x04
    int field_8;                                 // 0x08
};

struct tagBLOCK;
struct tagFLOWGRAPH {
    tagBLOCK *first;                             // 0x00
    tagBLOCK *last;                              // 0x04
};
struct tagGRAPH;

struct tagFUNC {
    tagSYMBOL *symbol;                           // 0x00
    int field_4;                                 // 0x04
    tagFLOWGRAPH *graph;                         // 0x08
};

struct tagBLOCK {
    tagBLOCK *next;                              // 0x00
    tagBLOCK *prev;                              // 0x04
    char field_8[0x10];
    unsigned flags;                              // 0x18
    char field_1c[0x8c];
    tagBV *field_a8;                             // 0xa8
    char field_ac[0xc];
    unsigned long field_b8;                      // 0xb8
};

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

// The compiler's thread state, named by its offset in the thread's block.
extern __declspec(thread) tagFUNC *tls_dccc;     // the function being compiled
extern __declspec(thread) int tls_1073c;         // 2: compiling with a profile

struct CContext {
    char pad_0[0x10734];
    int field_10734;                             // 0x10734
};
extern __declspec(thread) CContext tls_8;

// The context is reached through a pointer, which the assumption keeps in a register of its own.
static __forceinline CContext *Context()
{
    CContext *context = &tls_8;
    __assume(context != 0);
    return context;
}

// @ 0x1017e1c0 forced 0,2,9,11,13,14,12/1,3,4,5,6,7,8,10; conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; frame align pad; order 0 4 < 10
tagFUNC *__fastcall PtInlGetInlinee(tagFUNC *func, Tuple *t)
{
    tagBV *bits = func->symbol->inlineData->field_40;
    tagBLOCKLIST *entries = 0;
    unsigned long shape = 0;
    if (bits->head == 0 && Context()->field_10734 == 0)
        return func;
    tagFUNC *saved = tls_dccc;
    tls_dccc = func;
    WpaGenConstParamInfoUse(func);
    int removed = PtInlRemoveExitGotos(func);
    FgBuildFlowGraphMinimal(func, false);
    FgRemoveDuplicateArcs(func);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    LgFindReachableGraph(func->graph);
    GrInitUnvisited((tagGRAPH *)func->graph);
    GrInitUnvisited2((tagGRAPH *)func->graph);
    if (tls_1073c == 2) {
        PogoInlineDecodeAllEntries(func, &entries, &shape);
        for (tagBLOCK *block = func->graph->first; block; block = block->next)
            if (FbvTestBit(block->field_a8, func->graph->first->field_b8))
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
    tls_dccc = saved;
    return func;
}

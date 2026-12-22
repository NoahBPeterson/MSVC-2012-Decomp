// LurEndUnroll (lur.obj): tear down the loop unroller's state after unrolling.
#include "tuple.h"

struct tagBV;
struct tagSYM;

struct tagSYM {
    char pad_0[8];
    unsigned char kind;             // 0x08
    char pad_9[0x23];
    int field_2c;                   // 0x2c
    char pad_30[0x34];
};

struct SymbolPage {
    SymbolPage *next;               // 0x00
    tagSYM *end;                    // 0x04
    int field_8;                    // 0x08
    tagSYM symbols[1];              // 0x0c
};

struct SymbolTable {
    char pad_0[0x10];
    SymbolPage *pages;              // 0x10
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *field_1c;                // 0x1c
    Tuple *field_20;                // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;                // 0x00
    tagBLOCK *last;                 // 0x04
};

struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;            // 0x08
    char pad_c[0x3c];
    int lineBase;                   // 0x48
};

enum tagMEMPOOL {
    MEMPOOL_8 = 8,
    MEMPOOL_16 = 0x16,
    MEMPOOL_17 = 0x17,
    MEMPOOL_18 = 0x18,
};

extern __declspec(thread) tagBV *tls_f2dc;
extern __declspec(thread) SymbolTable *tls_11534;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_1074c;
extern __declspec(thread) int tls_10760;
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;

void __fastcall SbvFree(tagBV *bv);
void __fastcall SsaOptimizeEnd(tagFUNC *func);
void __fastcall LurClearVisited(tagFUNC *func);
void __fastcall freemem(tagMEMPOOL pool);
void __fastcall FgBuildFlowGraph(tagFUNC *func, int arg);
void __fastcall FgLoopRecog(tagFUNC *func, int flags);
int __fastcall PogoFgAnnotateFlowGraph(tagFUNC *func);
Tuple *__fastcall OptInstrExpr(Tuple *t);
void __fastcall GoptSingleUseCopyPropRebuildCandidateList(tagFUNC *func);
void __fastcall SsaClearContainingBlocks(tagFUNC *func);

// @ 0x10162350 forced 0,18,1,7,8,2,6,3,4,5,9,11,13,14,15,16,17/10,12; frame align pad
void __fastcall LurEndUnroll(tagFUNC *func, int arg2, int flag)
{
    if (flag != 0) {
        for (SymbolPage *page = tls_11534->pages; page; page = page->next) {
            for (tagSYM *sym = page->symbols; sym < page->end; ++sym) {
                if (sym->kind != 0x10)
                    sym->field_2c = 0;
            }
        }
        int one = 1;
        if (tls_1073c == 2)
            tls_1074c = one;
        FgBuildFlowGraph(func, arg2);
        FgLoopRecog(func, 0);
        if (tls_1073c == 2) {
            tls_1074c = 0;
            tls_10760 = one;
            PogoFgAnnotateFlowGraph(func);
        }
        tagFLOWGRAPH *graph = func->graph;
        Tuple *end = graph->last->field_20;
        Tuple *t = graph->first->field_1c->next;
        while (t != end) {
            Tuple *next = t->next;
            tls_dcbc = t->line;
            if (t->line)
                tls_dcb0 = t->line + func->lineBase;
            OptInstrExpr(t);
            t = next;
        }
        freemem(MEMPOOL_8);
        GoptSingleUseCopyPropRebuildCandidateList(func);
        SsaClearContainingBlocks(func);
    }
    SbvFree(tls_f2dc);
    tls_f2dc = 0;
    SsaOptimizeEnd(func);
    LurClearVisited(func);
    freemem(MEMPOOL_16);
    freemem(MEMPOOL_17);
    freemem(MEMPOOL_18);
}

// @ 0x10107230 forced 0,5,1,2,4,3,6,17,18,19,21,22,23,7,16,8,9,13,15,14,24,10,11,12/20
// WpaTDProcessFunc: whole-program analysis pass over one function: call sites first, then the
// per-block instruction walk, then the align/escape passes and, for a function that is not kept in
// SSA form, the graph teardown.
#include "tuple.h"

struct tagSYMBOL;
struct GRNODE {
    GRNODE *next;                   // 0x00
};
struct tagGRAPH {
    GRNODE *first;                  // 0x00
};
struct tagFG {
    tagGRAPH g;                     // 0x00
};
struct tagFUNC {
    char pad_0[8];
    tagFG *fg;                      // 0x08
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                   // 0x1c
    Tuple *end;                     // 0x20
};

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) int tls_dcf4;
extern int g_103f9858;              // WpaSawIntrinsicAC

void __fastcall PtInlProcessCallSite(tagFUNC *f, Tuple *t, tagSYMBOL *feSym);
void __fastcall WpaTDEnterFunc(tagFUNC *f);
void __fastcall WpaTDProcessCallInstructionTarget(tagFUNC *f, tagBLOCK *blk, Tuple *t, tagSYMBOL *feSym);
void __fastcall WpaTDSimulateMemRefAlignInfoUse(tagFUNC *f);
void __fastcall ECGEscapeAnalysisProcessFunction(tagFUNC *f);
void __fastcall SsaOptimizeEnd(tagFUNC *f);
void __fastcall FgFreeExistingGraph(tagFUNC *f);
void __fastcall LayoutSetPogoLiveData(tagFUNC *f);

// The first test reads the number through this, the second does not: the original keeps two copies of it.
static __forceinline bool IsIntrinsic(Tuple *t, unsigned short num)
{
    unsigned short n = t->intrinNum;
    __assume(t != 0);
    return num == n;
}

void __fastcall WpaTDProcessFunc(tagFUNC *f)
{
    for (Tuple *t = ((tagBLOCK *)f->fg->g.first)->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0xe)
            PtInlProcessCallSite(f, t, Tuple::GetCallFeSym(t));
    }
    WpaTDEnterFunc(f);
    for (GRNODE *b = f->fg->g.first; b; b = b->next) {
        tagBLOCK *blk = (tagBLOCK *)b;
        for (Tuple *t = blk->first->next; t != blk->end; t = t->next) {
            if (!(t->flags & 1))
                continue;
            if (t->kind == 0x12 && (IsIntrinsic(t, 0xac) || 0xad == t->intrinNum))
                g_103f9858 = 1;
            if (t->kind == 0xe)
                WpaTDProcessCallInstructionTarget(f, blk, t, Tuple::GetCallFeSym(t));
        }
    }
    if (PogoMasterFlag.value == 2)
        LayoutSetPogoLiveData(f);
    WpaTDSimulateMemRefAlignInfoUse(f);
    ECGEscapeAnalysisProcessFunction(f);
    if (tls_dcf4 && !FWvmSafe.value) {
        SsaOptimizeEnd(f);
        FgFreeExistingGraph(f);
    }
}

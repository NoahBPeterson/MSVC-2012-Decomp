#include "context.h"
struct tagFUNC;
int __fastcall IsDPDebugCodegen();
void __fastcall sub_10234540(tagFUNC *);
void __fastcall FgSimpleFoldCmps(tagFUNC *);
void __fastcall FgBuildFlowGraph(tagFUNC *, int);
void __fastcall FgDFOReorderLoopRecogEx(tagFUNC *, int, int);
void __fastcall MscRemoveAcyclicScopeEntryKills(tagFUNC *);

struct PointsToAnalysis {
    unsigned fields[7];
    PointsToAnalysis(tagFUNC *);
    void __thiscall Preprocess();
    void __thiscall AddressOfPropagation();
    void __thiscall InitializeTags();
    void __thiscall Analyze();
};

// @ 0x1022c9b0 forced conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1
void __fastcall DPPointsToAnalysis(tagFUNC *func)
{
    if (IsDPDebugCodegen())
        sub_10234540(func);
    FgSimpleFoldCmps(func);
    FgBuildFlowGraph(func, 0);
    FgDFOReorderLoopRecogEx(func, tlsContext.optimizing == 0, 0);
    MscRemoveAcyclicScopeEntryKills(func);
    PointsToAnalysis pta(func);
    pta.Preprocess();
    if (!tlsContext.optimizing)
        pta.AddressOfPropagation();
    pta.InitializeTags();
    pta.Analyze();
}

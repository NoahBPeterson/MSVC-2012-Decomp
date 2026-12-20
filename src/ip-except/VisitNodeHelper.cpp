// build: /Ob1 /EHs-c-
struct tagBV;
#pragma pack(push, 1)
struct tagCALLGRAPHNODE;
namespace InterProceduralExceptionOptimization {
class CppEHRegionNode {
public:
    tagBV *GetInFlightThrowInfoSymbols();
    bool GetHasUnknownInFlightThrownTypes();
    bool SetHasUnknownInFlightThrownTypes();
    bool UpdateInFlightThrowInfoSymbols(tagBV *symbols);
    bool Calls(tagCALLGRAPHNODE *node);
};
}
struct ExceptionSummary {
    char field_0[0x10];
    InterProceduralExceptionOptimization::CppEHRegionNode *root;
};
struct tagCALLGRAPHNODE {
    char field_0[0x96];
    ExceptionSummary *summary;
};
#pragma pack(pop)

namespace InterProceduralExceptionOptimization {

class PropagateInFlightThrownTypesVisitor {
    int field_0;
    tagCALLGRAPHNODE *node;
    unsigned char changed : 1;
public:
    void VisitNodeHelper(CppEHRegionNode *region);
};

// @ 0x10138ad0 layout
void PropagateInFlightThrownTypesVisitor::VisitNodeHelper(CppEHRegionNode *region)
{
    tagBV *symbols = region->GetInFlightThrowInfoSymbols();
    bool unknown = region->GetHasUnknownInFlightThrownTypes();
    if (!symbols && !unknown)
        return;
    tagCALLGRAPHNODE *callee = node;
    if (callee && region->Calls(callee)) {
        CppEHRegionNode *root = callee->summary->root;
        if (symbols && root->UpdateInFlightThrowInfoSymbols(symbols))
            changed = 1;
        if (unknown && root->SetHasUnknownInFlightThrownTypes())
            changed = 1;
    }
}
}

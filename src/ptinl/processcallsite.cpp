// Marks a callee as unfit for partial inlining when one of its call sites rules it out.
// build: ltcg
#include "func.h"
class Tuple;
struct tagMOD;
struct tagCALLGRAPHNODE {
    char field_0[0xb2];
    unsigned char flags_b2;
    char field_b3[0x49];
    unsigned long flags_fc;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x2f];
    unsigned long field_3b_0 : 15;
    unsigned long isDefined : 1;
    unsigned long field_3b_16 : 16;
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)
int Opaque(Tuple *call, tagSYMBOL *symbol, int flag);
// Stand-in: the real one does not read its second argument.
__declspec(noinline) int InlCallTupleIsPtInlCandidate(Tuple *call, tagFUNC *, tagSYMBOL *symbol, int flag) { return Opaque(call, symbol, flag); }
int ValidateInlineeSwitches(tagMOD *module, tagSYMBOL *symbol);
int PtInlCGPathMixesSegments(tagCALLGRAPHNODE *from, tagCALLGRAPHNODE *to);
int PtInlCGPathMixesPrecision(tagCALLGRAPHNODE *from, tagCALLGRAPHNODE *to);
// A second caller, so that the link does not write one caller's constants into the stand-in.
int OtherCaller(Tuple *call, tagFUNC *func, tagSYMBOL *symbol, int flag) { return InlCallTupleIsPtInlCandidate(call, func, symbol, flag); }
static __forceinline int SsrIsDefined(tagSYMBOL *symbol)
{
    int defined = symbol->isDefined;
    if (defined)
        defined = 1;
    return defined;
}
int Other(tagSYMBOL *symbol) { return SsrIsDefined(symbol) + 1; }
// @ 0x10107330 forced 0,1,2,3,11,12,4,5,6,7,8,10,9
void PtInlProcessCallSite(tagFUNC *func, Tuple *call, tagSYMBOL *symbol)
{
    if (!symbol)
        return;
    int defined = SsrIsDefined(symbol);
    if (!defined)
        return;
    tagCALLGRAPHNODE *node = symbol->node;
    if (!node || !(node->flags_fc & 0x100))
        return;
    tagCALLGRAPHNODE *caller = func->symbol->node;
    if ((caller->flags_b2 & 0x10) || !InlCallTupleIsPtInlCandidate(call, func, symbol, 0)
        || !ValidateInlineeSwitches(func->symbol->module, symbol) || PtInlCGPathMixesSegments(caller, node)
        || PtInlCGPathMixesPrecision(caller, node))
        node->flags_fc &= ~0x100;
}


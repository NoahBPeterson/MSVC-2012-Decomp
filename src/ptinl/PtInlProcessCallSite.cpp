// Partial inlining: drops the partial-inline flag of a callee when this call site cannot take it.
#include "tuple.h"

struct tagCALLGRAPHNODE {
    char field_0[0xb2];
    unsigned char precisionFlags;
    char field_b3[0x49];
    unsigned flags_fc;
};
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x2f];
    unsigned flags_3b;                              // 0x3b, unaligned
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;
};

int __fastcall InlCallTupleIsPtInlCandidate(Tuple *, Tuple *, tagSYMBOL *, int);
int __fastcall ValidateInlineeSwitches(tagMOD *, tagSYMBOL *);
int __fastcall PtInlCGPathMixesSegments(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *);
int __fastcall PtInlCGPathMixesPrecision(tagCALLGRAPHNODE *, tagCALLGRAPHNODE *);

// @ 0x10107330 open 92% frame: original has no 8-byte pad slot (one push ecx) and puts the flag-clear block last (profile order); ours has the pad and clears inline. The shr/and flag test needs the flag in a local set under if (sym)
void __fastcall PtInlProcessCallSite(tagFUNC *func, Tuple *call, tagSYMBOL *sym)
{
    unsigned flag = 0;
    if (sym)
        flag = (sym->flags_3b >> 15) & 1;
    if (!flag)
        return;
    tagCALLGRAPHNODE *callee = sym->node;
    if (!callee || !(callee->flags_fc & 0x100))
        return;
    tagCALLGRAPHNODE *caller = func->symbol->node;
    if (!(caller->precisionFlags & 0x10)
        && InlCallTupleIsPtInlCandidate(call, call, sym, 0)
        && ValidateInlineeSwitches(func->symbol->module, sym)
        && !PtInlCGPathMixesSegments(caller, callee)
        && !PtInlCGPathMixesPrecision(caller, callee))
        return;
    callee->flags_fc &= ~0x100u;
}

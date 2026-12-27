// The user-tunable inline heuristics, copied into the compiler's constant block.
#include "fleet/tuple_s012.h"

#include "inlineconsts.h"

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled { public: T value; operator T() const { return value; } };
typedef AccessControlled<int, ValidateNoWorkerWrite> Setting;

extern Setting InlSizeLimitUsr, InlSpeedLimitUsr, InlFoldCmpSpeedWeightUsr, InlFoldInLoopCmpSpeedWeightUsr;
extern Setting InlOneCallSizeAdj1Usr, InlOneCallSizeAdj2Usr, InlOneCallSizeAdj3Usr, InlOneCallSizeAdj4Usr;
extern Setting InlFewCallSizeAdjUsr, InlUserInlineSizeAdjUsr, InlMaxLoopSizeAllowedUsr;
extern Setting InlConstArgSpeedWeightUsr, InlCodeAddrArgSpeedWeightUsr, InlDataAddrArgSpeedWeightUsr;
extern Setting InlInlinedPureFunctionWeightUsr, InlNoBranchSizeAdjUsr, InlLoopDenomUsr, InlDenomUsr;
extern Setting InlNewInnerLoopNumerUsr, InlNewInnerLoopDenomUsr, InlNewOuterLoopNumerUsr, InlNewOuterLoopDenomUsr;
extern Setting InlNewLoopWeightingUsr, InlCRMaxUsr;
extern Setting InlRPUnknownHighUsr, InlLifeTimesUnknownMaxUsr, InlRPNonLeafCalleeAdjUsr;
extern Setting InlRPInline2GloboptAdjUsr, InlRPInline2GloboptLoopAdjUsr, InlLifeTimesCriticalUsr;
extern Setting InlLifeTimesMonsterDenomUsr, InlLifeTimesFactorUsr, InlLifeTimesFactor2Usr;
extern Setting InlRPCriticalUsr, InlRPMonsterDenomUsr, InlRPFactorUsr, InlRPFactor2Usr;
extern Setting InlNumLinesDbgLimitUsr;
extern Setting EmitIDRefProcSym;

// @ 0x100fc1d0 exact
void __fastcall InlInitUsrSetting(tagINLINECONSTS *p)
{
    p->sizeLimit = InlSizeLimitUsr;
    p->speedLimit = InlSpeedLimitUsr;
    p->foldCmpSpeedWeight = InlFoldCmpSpeedWeightUsr;
    p->foldInLoopCmpSpeedWeight = InlFoldInLoopCmpSpeedWeightUsr;
    p->oneCallSizeAdj1 = InlOneCallSizeAdj1Usr;
    p->oneCallSizeAdj2 = InlOneCallSizeAdj2Usr;
    p->oneCallSizeAdj3 = InlOneCallSizeAdj3Usr;
    p->oneCallSizeAdj4 = InlOneCallSizeAdj4Usr;
    p->fewCallSizeAdj = InlFewCallSizeAdjUsr;
    p->userInlineSizeAdj = InlUserInlineSizeAdjUsr;
    p->maxLoopSizeAllowed = InlMaxLoopSizeAllowedUsr;
    p->constArgSpeedWeight = InlConstArgSpeedWeightUsr;
    p->codeAddrArgSpeedWeight = InlCodeAddrArgSpeedWeightUsr;
    p->dataAddrArgSpeedWeight = InlDataAddrArgSpeedWeightUsr;
    p->inlinedPureFunctionWeight = InlInlinedPureFunctionWeightUsr;
    p->noBranchSizeAdj = InlNoBranchSizeAdjUsr;
    p->loopDenom = InlLoopDenomUsr;
    p->denom = InlDenomUsr;
    p->newInnerLoopNumer = InlNewInnerLoopNumerUsr;
    p->newInnerLoopDenom = InlNewInnerLoopDenomUsr;
    p->newOuterLoopNumer = InlNewOuterLoopNumerUsr;
    p->newOuterLoopDenom = InlNewOuterLoopDenomUsr;
    p->newLoopWeighting = InlNewLoopWeightingUsr;
    p->crMax = InlCRMaxUsr;
    p->rpUnknownHigh = InlRPUnknownHighUsr;
    p->lifeTimesUnknownMax = InlLifeTimesUnknownMaxUsr;
    p->rpNonLeafCalleeAdj = InlRPNonLeafCalleeAdjUsr;
    p->rpInline2GloboptAdj = InlRPInline2GloboptAdjUsr;
    p->rpInline2GloboptLoopAdj = InlRPInline2GloboptLoopAdjUsr;
    p->lifeTimesCritical = InlLifeTimesCriticalUsr;
    p->lifeTimesMonsterDenom = InlLifeTimesMonsterDenomUsr;
    p->lifeTimesFactor = InlLifeTimesFactorUsr;
    p->lifeTimesFactor2 = InlLifeTimesFactor2Usr;
    p->rpCritical = InlRPCriticalUsr;
    p->rpMonsterDenom = InlRPMonsterDenomUsr;
    p->rpFactor = InlRPFactorUsr;
    p->rpFactor2 = InlRPFactor2Usr;
    if (EmitIDRefProcSym)
        p->numLinesDbgLimit = InlNumLinesDbgLimitUsr;
    else
        p->numLinesDbgLimit = 0x7fffffff;
}

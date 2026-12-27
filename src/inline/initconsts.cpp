// Default values of the inlining thresholds. Each group is initialised once from the user settings,
// then every still-zero knob is given its built-in value.
#include "inlineconsts.h"

extern tagINLINECONSTS InlNativeConsts;
extern tagINLINECONSTS InlNativeByteConsts;
extern tagINLINECONSTS InlWvmConsts;
extern void __fastcall InlInitUsrSetting(tagINLINECONSTS *c);

// @ 0x100fbf30 exact
void __fastcall InlInitWvm()
{
    InlInitUsrSetting(&InlWvmConsts);
    if (!InlWvmConsts.sizeLimit) InlWvmConsts.sizeLimit = 2;
    if (!InlWvmConsts.speedLimit) InlWvmConsts.speedLimit = 0x15;
    if (!InlWvmConsts.foldCmpSpeedWeight) InlWvmConsts.foldCmpSpeedWeight = 8;
    if (!InlWvmConsts.denom) InlWvmConsts.denom = 10;
    if (!InlWvmConsts.newInnerLoopNumer) InlWvmConsts.newInnerLoopNumer = 1;
    if (!InlWvmConsts.newInnerLoopDenom) InlWvmConsts.newInnerLoopDenom = 2;
    if (!InlWvmConsts.newOuterLoopNumer) InlWvmConsts.newOuterLoopNumer = 2;
    if (!InlWvmConsts.newOuterLoopDenom) InlWvmConsts.newOuterLoopDenom = 3;
    if (!InlWvmConsts.oneCallSizeAdj1) InlWvmConsts.oneCallSizeAdj1 = 15;
    if (!InlWvmConsts.oneCallSizeAdj4) InlWvmConsts.oneCallSizeAdj4 = 15;
    if (!InlWvmConsts.crMax) InlWvmConsts.crMax = 10;
    if (!InlWvmConsts.field_44) InlWvmConsts.field_44 = -1;
    if (!InlWvmConsts.userInlineSizeAdj) InlWvmConsts.userInlineSizeAdj = 2;
    if (!InlWvmConsts.noBranchSizeAdj) InlWvmConsts.noBranchSizeAdj = 8;
    if (!InlWvmConsts.field_58) InlWvmConsts.field_58 = 2;
    if (!InlWvmConsts.maxLoopSizeAllowed) InlWvmConsts.maxLoopSizeAllowed = 15;
    if (!InlWvmConsts.constArgSpeedWeight) InlWvmConsts.constArgSpeedWeight = 2;
    if (!InlWvmConsts.dataAddrArgSpeedWeight) InlWvmConsts.dataAddrArgSpeedWeight = 2;
    if (!InlWvmConsts.codeAddrArgSpeedWeight) InlWvmConsts.codeAddrArgSpeedWeight = 4;
    if (!InlWvmConsts.field_70) InlWvmConsts.field_70 = 2;
    if (!InlWvmConsts.field_74) InlWvmConsts.field_74 = 3;
    if (!InlWvmConsts.field_78) InlWvmConsts.field_78 = 3;
    if (!InlWvmConsts.field_7c) InlWvmConsts.field_7c = 6;
    if (!InlWvmConsts.field_80) InlWvmConsts.field_80 = 4;
    if (!InlWvmConsts.loopDenom) InlWvmConsts.loopDenom = 5;
    if (!InlWvmConsts.field_50) InlWvmConsts.field_50 = 1;
    if (!InlWvmConsts.field_54) InlWvmConsts.field_54 = 1;
    if (!InlWvmConsts.rpUnknownHigh) InlWvmConsts.rpUnknownHigh = 0x10;
    if (!InlWvmConsts.lifeTimesUnknownMax) InlWvmConsts.lifeTimesUnknownMax = 0x40;
    if (!InlWvmConsts.rpNonLeafCalleeAdj) InlWvmConsts.rpNonLeafCalleeAdj = 3;
    if (!InlWvmConsts.rpInline2GloboptAdj) InlWvmConsts.rpInline2GloboptAdj = 8;
    if (!InlWvmConsts.rpInline2GloboptLoopAdj) InlWvmConsts.rpInline2GloboptLoopAdj = 15;
    if (!InlWvmConsts.lifeTimesCritical) InlWvmConsts.lifeTimesCritical = 0x30;
    if (!InlWvmConsts.lifeTimesMonsterDenom) InlWvmConsts.lifeTimesMonsterDenom = 4;
    if (!InlWvmConsts.lifeTimesFactor) InlWvmConsts.lifeTimesFactor = 1;
    if (!InlWvmConsts.lifeTimesFactor2) InlWvmConsts.lifeTimesFactor2 = 1;
    if (!InlWvmConsts.rpCritical) InlWvmConsts.rpCritical = 0xc;
    if (!InlWvmConsts.rpMonsterDenom) InlWvmConsts.rpMonsterDenom = 2;
    if (!InlWvmConsts.rpFactor) InlWvmConsts.rpFactor = 1;
    if (!InlWvmConsts.rpFactor2) InlWvmConsts.rpFactor2 = 3;
}

// @ 0x100fd570 exact
void __fastcall InlInitNativeByte()
{
    InlInitUsrSetting(&InlNativeByteConsts);
    if (!InlNativeByteConsts.sizeLimit) InlNativeByteConsts.sizeLimit = 0x20;
    if (!InlNativeByteConsts.speedLimit) InlNativeByteConsts.speedLimit = 0x64;
    if (!InlNativeByteConsts.foldCmpSpeedWeight) InlNativeByteConsts.foldCmpSpeedWeight = 0x28;
    if (!InlNativeByteConsts.foldInLoopCmpSpeedWeight) InlNativeByteConsts.foldInLoopCmpSpeedWeight = 0x40;
    if (!InlNativeByteConsts.oneCallSizeAdj1) InlNativeByteConsts.oneCallSizeAdj1 = 0x80;
    if (!InlNativeByteConsts.oneCallSizeAdj4) InlNativeByteConsts.oneCallSizeAdj4 = 0x100;
    if (!InlNativeByteConsts.field_44) InlNativeByteConsts.field_44 = 0xfffffff4;
    if (!InlNativeByteConsts.userInlineSizeAdj) InlNativeByteConsts.userInlineSizeAdj = 0x40;
    if (!InlNativeByteConsts.noBranchSizeAdj) InlNativeByteConsts.noBranchSizeAdj = 0x40;
    if (!InlNativeByteConsts.field_50) InlNativeByteConsts.field_50 = 8;
    if (!InlNativeByteConsts.field_54) InlNativeByteConsts.field_54 = 8;
    if (!InlNativeByteConsts.maxLoopSizeAllowed) InlNativeByteConsts.maxLoopSizeAllowed = 0x20;
    if (!InlNativeByteConsts.constArgSpeedWeight) InlNativeByteConsts.constArgSpeedWeight = 8;
    if (!InlNativeByteConsts.dataAddrArgSpeedWeight) InlNativeByteConsts.dataAddrArgSpeedWeight = 0x20;
    if (!InlNativeByteConsts.codeAddrArgSpeedWeight) InlNativeByteConsts.codeAddrArgSpeedWeight = 0x20;
    if (!InlNativeByteConsts.inlinedPureFunctionWeight) InlNativeByteConsts.inlinedPureFunctionWeight = 0x3c;
    if (!InlNativeByteConsts.field_7c) InlNativeByteConsts.field_7c = 0x1e;
    if (!InlNativeByteConsts.field_80) InlNativeByteConsts.field_80 = 0xf;
    if (!InlNativeByteConsts.loopDenom) InlNativeByteConsts.loopDenom = 3;
    if (!InlNativeByteConsts.denom) InlNativeByteConsts.denom = 10;
    if (!InlNativeByteConsts.newInnerLoopNumer) InlNativeByteConsts.newInnerLoopNumer = 1;
    if (!InlNativeByteConsts.newInnerLoopDenom) InlNativeByteConsts.newInnerLoopDenom = 2;
    if (!InlNativeByteConsts.newOuterLoopNumer) InlNativeByteConsts.newOuterLoopNumer = 2;
    if (!InlNativeByteConsts.newOuterLoopDenom) InlNativeByteConsts.newOuterLoopDenom = 3;
    if (!InlNativeByteConsts.crMax) InlNativeByteConsts.crMax = 10;
    if (!InlNativeByteConsts.fewCallSizeAdj) InlNativeByteConsts.fewCallSizeAdj = 5;
    if (!InlNativeByteConsts.field_58) InlNativeByteConsts.field_58 = 0x14;
    if (!InlNativeByteConsts.field_70) InlNativeByteConsts.field_70 = 2;
    if (!InlNativeByteConsts.field_74) InlNativeByteConsts.field_74 = 3;
    if (!InlNativeByteConsts.field_78) InlNativeByteConsts.field_78 = 3;
}

// @ 0x100fd390 exact
void __fastcall InlInitNative()
{
    InlInitUsrSetting(&InlNativeConsts);
    if (!InlNativeConsts.sizeLimit) InlNativeConsts.sizeLimit = 2;
    if (!InlNativeConsts.speedLimit) InlNativeConsts.speedLimit = 0x14;
    if (!InlNativeConsts.foldCmpSpeedWeight) InlNativeConsts.foldCmpSpeedWeight = 5;
    if (!InlNativeConsts.denom) InlNativeConsts.denom = 10;
    if (!InlNativeConsts.newInnerLoopNumer) InlNativeConsts.newInnerLoopNumer = 1;
    if (!InlNativeConsts.newInnerLoopDenom) InlNativeConsts.newInnerLoopDenom = 2;
    if (!InlNativeConsts.newOuterLoopNumer) InlNativeConsts.newOuterLoopNumer = 2;
    if (!InlNativeConsts.newOuterLoopDenom) InlNativeConsts.newOuterLoopDenom = 3;
    if (!InlNativeConsts.oneCallSizeAdj1) InlNativeConsts.oneCallSizeAdj1 = 15;
    if (!InlNativeConsts.oneCallSizeAdj4) InlNativeConsts.oneCallSizeAdj4 = 15;
    if (!InlNativeConsts.crMax) InlNativeConsts.crMax = 10;
    if (!InlNativeConsts.fewCallSizeAdj) InlNativeConsts.fewCallSizeAdj = 5;
    if (!InlNativeConsts.field_44) InlNativeConsts.field_44 = -1;
    if (!InlNativeConsts.userInlineSizeAdj) InlNativeConsts.userInlineSizeAdj = 2;
    if (!InlNativeConsts.noBranchSizeAdj) InlNativeConsts.noBranchSizeAdj = 8;
    if (!InlNativeConsts.field_58) InlNativeConsts.field_58 = 0x14;
    if (!InlNativeConsts.maxLoopSizeAllowed) InlNativeConsts.maxLoopSizeAllowed = 15;
    if (!InlNativeConsts.constArgSpeedWeight) InlNativeConsts.constArgSpeedWeight = 2;
    if (!InlNativeConsts.dataAddrArgSpeedWeight) InlNativeConsts.dataAddrArgSpeedWeight = 1;
    if (!InlNativeConsts.codeAddrArgSpeedWeight) InlNativeConsts.codeAddrArgSpeedWeight = 4;
    if (!InlNativeConsts.field_70) InlNativeConsts.field_70 = 2;
    if (!InlNativeConsts.field_74) InlNativeConsts.field_74 = 3;
    if (!InlNativeConsts.field_78) InlNativeConsts.field_78 = 3;
    if (!InlNativeConsts.field_7c) InlNativeConsts.field_7c = 6;
    if (!InlNativeConsts.field_80) InlNativeConsts.field_80 = 4;
    if (!InlNativeConsts.loopDenom) InlNativeConsts.loopDenom = 3;
    if (!InlNativeConsts.field_50) InlNativeConsts.field_50 = 1;
    if (!InlNativeConsts.field_54) InlNativeConsts.field_54 = 1;
}

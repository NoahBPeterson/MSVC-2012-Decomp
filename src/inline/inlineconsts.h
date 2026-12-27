#pragma once
// The numbers the inliner decides by. The names are those of the settings that InlInitUsrSetting (settings.cpp) copies into them;
// a field_N has no setting. There are three sets (const_sets.cpp), and InlSetConsts copies the one in use to tlsContext.tls_eae4.
struct tagINLINECONSTS {
    int sizeLimit;                               // 0x00
    int speedLimit;                              // 0x04
    int foldCmpSpeedWeight;                      // 0x08
    int foldInLoopCmpSpeedWeight;                // 0x0c
    int loopDenom;                               // 0x10
    int denom;                                   // 0x14
    int newInnerLoopNumer;                       // 0x18
    int newInnerLoopDenom;                       // 0x1c
    int newOuterLoopNumer;                       // 0x20
    int newOuterLoopDenom;                       // 0x24
    int newLoopWeighting;                        // 0x28
    int oneCallSizeAdj1;                         // 0x2c
    int oneCallSizeAdj2;                         // 0x30
    int oneCallSizeAdj3;                         // 0x34
    int oneCallSizeAdj4;                         // 0x38
    int crMax;                                   // 0x3c
    int fewCallSizeAdj;                          // 0x40
    int field_44;                                // 0x44
    int userInlineSizeAdj;                       // 0x48
    int noBranchSizeAdj;                         // 0x4c
    int field_50;                                // 0x50
    int field_54;                                // 0x54
    int field_58;                                // 0x58
    int maxLoopSizeAllowed;                      // 0x5c
    int constArgSpeedWeight;                     // 0x60
    int dataAddrArgSpeedWeight;                  // 0x64
    int codeAddrArgSpeedWeight;                  // 0x68
    int inlinedPureFunctionWeight;               // 0x6c
    int field_70;                                // 0x70
    int field_74;                                // 0x74
    int field_78;                                // 0x78
    int field_7c;                                // 0x7c
    int field_80;                                // 0x80
    int rpUnknownHigh;                           // 0x84
    int lifeTimesUnknownMax;                     // 0x88
    int rpNonLeafCalleeAdj;                      // 0x8c
    int rpInline2GloboptAdj;                     // 0x90
    int rpInline2GloboptLoopAdj;                 // 0x94
    int lifeTimesCritical;                       // 0x98
    int lifeTimesMonsterDenom;                   // 0x9c
    int lifeTimesFactor;                         // 0xa0
    int lifeTimesFactor2;                        // 0xa4
    int rpCritical;                              // 0xa8
    int rpMonsterDenom;                          // 0xac
    int rpFactor;                                // 0xb0
    int rpFactor2;                               // 0xb4
    int numLinesDbgLimit;                        // 0xb8
};

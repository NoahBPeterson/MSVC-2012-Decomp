// Runs the loop optimizer's passes over one loop.
#include "context.h"
struct tagFUNC;
struct tagBLOCK {
    int field_0[6];
    unsigned flags;                 // 0x18
};
struct tagLOOP {
    int field_0[3];
    tagBLOCK *preheader;            // 0x0c
};
struct tagBV;
int InDPStubProcessing();
int DPLoopHasBarriers(tagLOOP *loop);
int LoptFindInductionVariables(tagLOOP *loop);
int LoptCheckEquivClassVars(tagLOOP *loop);
void SbvFreeList(tagBV *set);
void LoptDeadStores(tagLOOP *loop, int mode);
void LoptOptimizeBlocks(tagLOOP *loop, tagFUNC *func, int mode);
void LoptStrengthReduce(tagLOOP *loop, tagFUNC *func, unsigned char changed);
void LoptInit(tagLOOP *loop);
void LoptFindNonInductionVariables(tagLOOP *loop);
void LoptCalcDefUse(tagLOOP *loop);
void LoptSaveInitInfo(tagLOOP *loop);
void LoptBuildAddressModes(tagLOOP *loop);
void LoptSaveSubsumeInductionVariableInfo(tagLOOP *loop);
void LoptTerm(tagLOOP *loop);
unsigned char LoptCalcLoopCount(tagLOOP *loop, tagFUNC *func);
unsigned char LoptCombineInductionVariables(tagLOOP *loop, tagFUNC *func);
unsigned char LoptScalarReplace(tagLOOP *loop, tagFUNC *func);
unsigned char LoptRemoveEmptyLoop(tagLOOP *loop, tagFUNC *func);
void LoptOptimizeLandingPadPhase1(tagLOOP *loop, tagFUNC *func);
void LoptOptimizeLandingPadPhase2(tagLOOP *loop, tagFUNC *func);
void LoptEliminateInductionVariables(tagLOOP *loop, tagFUNC *func);
void LoptBlockMoveInit(tagLOOP *loop, tagFUNC *func);
void LoptLinearFunctionTestReplace(tagLOOP *loop, tagFUNC *func);
void LoptCountedLoop(tagLOOP *loop, tagFUNC *func);
void LoptHoistFinalValues(tagLOOP *loop, tagFUNC *func);
void LoptSubsumeInductionVariables(tagLOOP *loop, tagFUNC *func);
void LoptCleanUpLoop(tagLOOP *loop, tagFUNC *func);
// @ 0x1015d8c0 forced 0,2,3,4,6,8,9,5,7/1; conv ?LoptTerm@@YIXPAUtagLOOP@@@Z dead=0; conv ?LoptSubsumeInductionVariables@@YIXPAUtagLOOP@@PAUtagFUNC@@@Z dead=1; conv ?LoptCleanUpLoop@@YIXPAUtagLOOP@@PAUtagFUNC@@@Z dead=1; frame align pad; order 3 15 < 14
void LoptOptimizeLoop(tagLOOP *loop, tagFUNC *func)
{
    if (InDPStubProcessing() && DPLoopHasBarriers(loop))
        return;
    if (loop->preheader->flags & 0x2000000)
        return;
    LoptInit(loop);
    LoptFindNonInductionVariables(loop);
    unsigned char changed = LoptFindInductionVariables(loop);
    LoptCalcDefUse(loop);
    LoptCheckEquivClassVars(loop);
    if (LoptCalcLoopCount(loop, func)) {
        tlsContext.inLoopOpt = 1;
        changed |= LoptCombineInductionVariables(loop, func);
        changed |= LoptScalarReplace(loop, func);
        tlsContext.tls_de04 = 1;
        SbvFreeList(tlsContext.tls_dd90);
        LoptStrengthReduce(loop, func, changed);
        LoptOptimizeLandingPadPhase1(loop, func);
        LoptSaveInitInfo(loop);
        LoptEliminateInductionVariables(loop, func);
        LoptBlockMoveInit(loop, func);
        LoptCalcDefUse(loop);
        LoptCombineInductionVariables(loop, func);
        LoptCalcDefUse(loop);
        LoptLinearFunctionTestReplace(loop, func);
        LoptEliminateInductionVariables(loop, func);
        LoptCalcDefUse(loop);
        LoptBuildAddressModes(loop);
        tlsContext.tls_de04 = 0;
        LoptCalcDefUse(loop);
        LoptCountedLoop(loop, func);
        LoptCalcDefUse(loop);
        LoptHoistFinalValues(loop, func);
        LoptSaveSubsumeInductionVariableInfo(loop);
        LoptSubsumeInductionVariables(loop, func);
        unsigned char removed = LoptRemoveEmptyLoop(loop, func);
        LoptOptimizeLandingPadPhase2(loop, func);
        if (removed) {
            LoptOptimizeBlocks(loop, func, 5);
            LoptDeadStores(loop, 3);
        }
        LoptCleanUpLoop(loop, func);
        tlsContext.inLoopOpt = 0;
    } else {
        LoptOptimizeBlocks(loop, func, 0);
        LoptDeadStores(loop, 0);
    }
    LoptTerm(loop);
}

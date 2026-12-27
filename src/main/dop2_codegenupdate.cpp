// Runs register allocation, frame layout and stack allocation for a function, stopping when the compile is aborted.
#include "context.h"
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
struct tagSYM;
struct tagBV;
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x48];
    int alignment;
    char field_50[0xc];
    unsigned char ownAlignment : 1;
    unsigned char field_5c_1 : 7;
    char field_5d[0x87];
    unsigned flags;
};
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;
extern AccessControlled<int, ValidateNoWorkerWrite> UseLinScan;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
void LinScanRegAlloc(tagFUNC *);
void NColor(tagFUNC *);
void RegSimpleAssignBody(tagFUNC *);
void StkSetStackAlignment(tagFUNC *);
void MdmSetFramePointerRegs(tagFUNC *);
void RgnMdInitializeUWHelper(tagFUNC *);
void MdmInitParamShadowUsage(tagFUNC *);
void MdmCalculateFrameInfo(tagFUNC *);
void MdmInsertEntryExit(tagFUNC *);
class StackPack {
    void *field_0, *colors;
    int elementCount;
    tagBV **interference;
    tagSYM *temps;
    unsigned char skipLiveness;
    char field_15[7];
    int field_1c;
    tagSYM **elements;
    int field_24, colorCount, tempCount, field_30;
public:
    StackPack() : elements(0), field_24(0) {}
protected:
    void StkStackAlloc(tagFUNC *);
    friend void dop2_CodegenUpdate(tagFUNC *);
};
static __forceinline void CheckAbort()
{
    if (AbortInProgress)
        ExitPass(0x80);
    tlsContext.line = 0;
}
// @ 0x10092120 forced 0,2,3,4,6,7,8,11,13,15,16,19,22,24,26,28,5,20,21,17,18,25/1,9,10,12,14,23,27
void dop2_CodegenUpdate(tagFUNC *func)
{
    CheckAbort();
    if (UseNewColor.value && !tlsContext.tls_f6d8) {
        if (!tlsContext.optimizing || FWvmSafe.value) {
            if (UseLinScan.value && tlsContext.profileMode != 1)
                LinScanRegAlloc(func);
            else
                NColor(func);
        }
    } else
        RegSimpleAssignBody(func);
    tlsContext.line = 0;
    CheckAbort();
    StkSetStackAlignment(func);
    if (!func->ownAlignment || func->symbol->flags & 0x400) {
        func->ownAlignment = 0;
        func->alignment = 0x10;
    }
    MdmSetFramePointerRegs(func);
    tlsContext.line = 0;
    if ((func->flags & 0xa00000) && !(func->flags & 0x80000))
        RgnMdInitializeUWHelper(func);
    if (tlsContext.optimizing && !FWvmSafe.value)
        MdmInitParamShadowUsage(func);
    CheckAbort();
    StackPack pack;
    pack.StkStackAlloc(func);
    tlsContext.line = 0;
    CheckAbort();
    MdmCalculateFrameInfo(func);
    tlsContext.line = 0;
    CheckAbort();
    MdmInsertEntryExit(func);
    tlsContext.line = 0;
}

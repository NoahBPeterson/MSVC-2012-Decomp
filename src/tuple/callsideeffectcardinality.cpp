// Counts the globals a call may change, or gives -1 when that is unknown.
#include "tuple.h"
#include "context.h"
struct tagSYM { char field_0[12]; tagSYM *base; char field_10[16]; int number; long size, offset; };
struct tagSSRTREE;
class BottomUpInformation {
public:
    bool get_ipNoGlobalStateMods();
    tagSSRTREE *get_ipKilledGlobs();
};
struct CallSummary { char field_0[0x50]; BottomUpInformation bottomUp; };
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x10];
    unsigned char storage;
    char field_35[2];
    Tuple *label;
    unsigned bits;
    char field_3f[0x19];
    CallSummary *info;
    unsigned field_5c;
};
#pragma pack(pop)
#include "accessors.h"
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
enum FPMOperation { FPM_OP_29 = 0x1d };
unsigned char FPMOperationIsAllowed(FPMOperation);
unsigned long SsrTreeCardinality(tagSSRTREE *);
tagSSRTREE *WpaGet_SS_EEIPKILLEDSAFEGLOBS(tagSYMBOL *);
int WpaGet_SS_EEIPSAFEGLOBALNOTKILLED(tagSYMBOL *);
CHECKED_READ(info)
// @ 0x10181420 forced 0,1,2,3,4,5,6,7,9,11,12,14,10,13/8; frame align pad
unsigned long Tuple::CallSideEffectCardinality(Tuple *t)
{
    if (CGnodes.value && !tlsContext.tls_dd00) {
        tagSYMBOL *fe = GetCallFeSym(t);
        if (fe && fe->storage == 4 && (fe->bits & 0x8000) && !(fe->field_5c & 0x20000) && !(t->field_40_40[1] & 4)) {
            if (!FPMOperationIsAllowed(FPM_OP_29) || !CallHasIEEE(t)) {
                if (Read_info(fe)->bottomUp.get_ipNoGlobalStateMods())
                    return 0;
                if (WpaGet_SS_EEIPSAFEGLOBALNOTKILLED(fe)) {
                    unsigned long count = SsrTreeCardinality(Read_info(fe)->bottomUp.get_ipKilledGlobs());
                    return SsrTreeCardinality(WpaGet_SS_EEIPKILLEDSAFEGLOBS(fe)) + count;
                }
            }
        }
    }
    return -1;
}

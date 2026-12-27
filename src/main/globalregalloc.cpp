#include "context.h"
struct tagFUNC;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;

void __fastcall FgEarlyTailDup(tagFUNC *);
void __fastcall Globregs(tagFUNC *);
void __fastcall NColor(tagFUNC *);
void __fastcall Color(tagFUNC *);

// @ 0x1016a620 forced 0,1,2,4,5,6,8,9,10,12,16,17,3,7,11/13,14,15
void __fastcall dop2_GlobalRegAlloc(tagFUNC *func)
{
    if (tlsContext.favorSpeed && tlsContext.profileMode != 1) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        FgEarlyTailDup(func);
        tlsContext.line = 0;
    }
    if (!tlsContext.tls_f6d8) {
        if (AbortInProgress)
            ExitPass(0x80);
        tlsContext.line = 0;
        Globregs(func);
        tlsContext.line = 0;
    }
    if (!tlsContext.tls_f6d8) {
        if (UseNewColor.value) {
            if (AbortInProgress)
                ExitPass(0x80);
            tlsContext.line = 0;
            NColor(func);
            tlsContext.line = 0;
        } else {
            if (AbortInProgress)
                ExitPass(0x80);
            tlsContext.line = 0;
            Color(func);
            tlsContext.line = 0;
        }
    }
}

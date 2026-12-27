// MscProcessPragstat from misc.obj: takes the pragma state of a function over into the options of the thread.
#include "context.h"

#pragma pack(push, 1)
struct ProcInfo {
    char field_0[0xb7];
    unsigned pragstat;              // 0xb7
};
#pragma pack(pop)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned field_20;              // 0x20
    char field_24[0x34];
    ProcInfo *proc;                 // 0x58
    unsigned field_5c;              // 0x5c
};
struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    char field_4[0x1c];
    unsigned pragstat;              // 0x20
};

// The low byte of the pragma state: the run-time checks.
struct PragmaChecks {
    unsigned char field_0 : 3;
    unsigned char stackVerify : 1;  // 3
    unsigned char field_4 : 1;
    unsigned char uninit : 1;       // 5
    unsigned char shortening : 1;   // 6
    unsigned char field_7 : 1;
};
enum RtcKind { RTC_STACK_VERIFY = 3, RTC_UNINIT = 5, RTC_SHORTENING = 6 };
// One accessor with a choice, by value: the original extends the byte again for every bit, and a separate accessor
// for each bit lets c2 share the extended byte.
static __forceinline int IsCheckOn(PragmaChecks checks, int kind)
{
    __assume(kind < 32);
    return kind == RTC_SHORTENING ? checks.shortening
        : kind == RTC_STACK_VERIFY ? checks.stackVerify
        : checks.uninit;
}

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass, PogoMasterFlag, FPogoOverride, RTC_GZFlag, FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e8100;
void WvmMdInitEntry();
void PogoOverridePragStat(tagSYMBOL *function);

// @ 0x10189b30 forced 0,3,4,6,8,10,13,15,16,18,21,24,26,27,19,20,25,1,2,5~,11,17/7,9,12,14,22,23
void __fastcall MscProcessPragstat(tagFUNC *function)
{
    unsigned stat = function->pragstat;
    if (NoCodeGenPass.value) {
        if (function->symbol->proc)
            function->symbol->proc->pragstat = stat;
    }
    unsigned defaultInt = stat >> 8 & 1;
    __assume(function != 0);        // keeps defaultInt a variable of its own
    tlsContext.defaultInt = defaultInt;
    tlsContext.stackCheck = stat >> 31 & 1;
    if (tlsContext.profileMode == 2 ||
        (NoCodeGenPass.value &&
         PogoMasterFlag.value == 2))
        tlsContext.pogoSpeed = stat >> 23 & 1;
    else
        tlsContext.favorSpeed = stat >> 23 & 1;
    if ((tlsContext.optimizeG = stat >> 18 & 1) != 0)
        function->pragstat |= 0x1000;
    tlsContext.optimizeG = 1;
    unsigned global = stat & 0x200000;
    tlsContext.tls_dd00 = global == 0;
    tlsContext.optimizing = global != 0;
    if (NoCodeGenPass.value) {
        if (!global)
            tlsContext.funcSymbol->field_20 |= 0x2000;
    }
    tlsContext.tls_dcf8 = stat >> 11 & 1;
    tlsContext.putShorteningConverts = IsCheckOn(*(PragmaChecks *)&stat, RTC_SHORTENING);
    tlsContext.rtcStackVerify = IsCheckOn(*(PragmaChecks *)&stat, RTC_STACK_VERIFY);
    int uninit = IsCheckOn(*(PragmaChecks *)&stat, RTC_UNINIT);
    tlsContext.uninitChecks = uninit;
    int checks = tlsContext.rtcStackVerify | tlsContext.putShorteningConverts;
    __assume(function != 0);        // keeps the two halves of the expression apart
    tlsContext.runtimeChecks = checks | uninit;
    if (FPogoOverride.value)
        PogoOverridePragStat(tlsContext.funcSymbol);
    if (tlsContext.runtimeChecks ||
        RTC_GZFlag.value) {
        tlsContext.tls_dd00 = 1;
        tlsContext.optimizing = 0;
        tlsContext.tls_dcf8 = 0;
    }
    WvmMdInitEntry();
    if (tlsContext.optimizing) {
        if (!FWvmSafe.value)
            tlsContext.tls_dcfc = 1;
    }
    if (g_103e8100.value) {
        if (tlsContext.funcSymbol->field_5c & 0x100) {
            tlsContext.tls_dd00 = 1;
            tlsContext.optimizing = 0;
            tlsContext.tls_dcfc = 0;
        }
    }
    tlsContext.keepOneSpecialLabel = tlsContext.optimizing &&
        !FWvmSafe.value;
}

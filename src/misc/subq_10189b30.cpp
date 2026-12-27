// MscProcessPragstat from misc.obj: takes the pragma state of a function over into the options of the thread.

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

// The thread's data from offset 8 on.
struct ThreadState {
    char field_0[0xdca8 - 8];
    int globalOptAndUnsafe;         // 0xdca8
    char field_dcac[0x28];
    int runtimeChecks;              // 0xdcd4
    int rtcShortening;              // 0xdcd8
    int rtcStackVerify;             // 0xdcdc
    int rtcUninit;                  // 0xdce0
    char field_dce4[0x10];
    int globalOpt;                  // 0xdcf4
    int fpo;                        // 0xdcf8
    int field_dcfc;
    int noGlobalOpt;                // 0xdd00
    int optimizeG;                  // 0xdd04
    int speed;                      // 0xdd08
    int defaultInt;                 // 0xdd0c
    int stackCheck;                 // 0xdd10
    char field_dd14[0x10];
    tagSYMBOL *function;            // 0xdd24
    char field_dd28[0x2a14];
    int pogoPass;                   // 0x1073c
    int pogoSpeed;                  // 0x10740
};
extern __declspec(thread) ThreadState tls_8;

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
    tls_8.defaultInt = defaultInt;
    tls_8.stackCheck = stat >> 31 & 1;
    if (tls_8.pogoPass == 2 ||
        (NoCodeGenPass.value &&
         PogoMasterFlag.value == 2))
        tls_8.pogoSpeed = stat >> 23 & 1;
    else
        tls_8.speed = stat >> 23 & 1;
    if ((tls_8.optimizeG = stat >> 18 & 1) != 0)
        function->pragstat |= 0x1000;
    tls_8.optimizeG = 1;
    unsigned global = stat & 0x200000;
    tls_8.noGlobalOpt = global == 0;
    tls_8.globalOpt = global != 0;
    if (NoCodeGenPass.value) {
        if (!global)
            tls_8.function->field_20 |= 0x2000;
    }
    tls_8.fpo = stat >> 11 & 1;
    tls_8.rtcShortening = IsCheckOn(*(PragmaChecks *)&stat, RTC_SHORTENING);
    tls_8.rtcStackVerify = IsCheckOn(*(PragmaChecks *)&stat, RTC_STACK_VERIFY);
    int uninit = IsCheckOn(*(PragmaChecks *)&stat, RTC_UNINIT);
    tls_8.rtcUninit = uninit;
    int checks = tls_8.rtcStackVerify | tls_8.rtcShortening;
    __assume(function != 0);        // keeps the two halves of the expression apart
    tls_8.runtimeChecks = checks | uninit;
    if (FPogoOverride.value)
        PogoOverridePragStat(tls_8.function);
    if (tls_8.runtimeChecks ||
        RTC_GZFlag.value) {
        tls_8.noGlobalOpt = 1;
        tls_8.globalOpt = 0;
        tls_8.fpo = 0;
    }
    WvmMdInitEntry();
    if (tls_8.globalOpt) {
        if (!FWvmSafe.value)
            tls_8.field_dcfc = 1;
    }
    if (g_103e8100.value) {
        if (tls_8.function->field_5c & 0x100) {
            tls_8.noGlobalOpt = 1;
            tls_8.globalOpt = 0;
            tls_8.field_dcfc = 0;
        }
    }
    tls_8.globalOptAndUnsafe = tls_8.globalOpt &&
        !FWvmSafe.value;
}

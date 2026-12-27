// The names of sections and groups of an object file, and a few settings of it.
extern const char *const TypesName, *const g_1001cac8, *const TlsName, *const SymbolsName, *const WvmFuncPtrRelocsName,
    *const XDataName, *const g_1001cadc;
extern const int Coff, Fortran, Fsize;
extern const char *const g_1001caec[6];
extern const wchar_t *const g_1001cb04;

// @ 0x1001cac4 data
const char *const TypesName = "$$TYPES";
// @ 0x1001cac8 data
const char *const g_1001cac8 = ".stls";
// @ 0x1001cacc data
const char *const TlsName = "_TLS";
// @ 0x1001cad0 data
const char *const SymbolsName = "$$SYMBOLS";
// @ 0x1001cad4 data
const char *const WvmFuncPtrRelocsName = ".rdata$ilfixup";
// @ 0x1001cad8 data
const char *const XDataName = ".xdata";
// @ 0x1001cadc data
const char *const g_1001cadc = ".pdata";

// Switches of older versions that have one value now.
// @ 0x1001cae0 data
const int Coff = 1;             // object files are COFF
// @ 0x1001cae4 data
const int Fortran = 0;
// @ 0x1001cae8 data
const int Fsize = 4;

// What the checks at run time (/RTC) refer to by name.
// @ 0x1001caec data
const char *const g_1001caec[6] = { "$rtcName$", "$rtcFrameData", "$rtcVarDesc", "_RTC_UninitUse", "_RTC_Shutdown", "_RTC_InitBase" };

// @ 0x1001cb04 data
const wchar_t *const g_1001cb04 = L"AsmTempFile";

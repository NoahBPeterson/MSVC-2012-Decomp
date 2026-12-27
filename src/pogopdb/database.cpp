// build: /GS /Oi /Oy /Zc:wchar_t-
#include "pogopdb.h"
#include <string.h>

extern AccessControlled<int, ValidateNoWorkerWrite> g_103fa248;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;

extern "C" __declspec(dllimport) void __stdcall PogoDbUpdateHistory(void *h, const unsigned short *tool);
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseModule();
extern "C" __declspec(dllimport) void __stdcall PogoDbClose();
void __fastcall PogoDumpPGUReport();

// @ 0x102164f0 exact
void __fastcall PogoCloseDatabase()
{
    struct History {
        __declspec(align(8)) char bytes[32];
        int field_20;
    } h;
    if (g_103fa248.value) {
        g_103fa248.value = 0;
        if (PogoMasterFlag.value == 1) {
            // Zero the 40-byte record (rep stosd); field_20 is set to 3 right after.
            for (int *p = (int *)h.bytes; p < (int *)(h.bytes + 0x28); ++p)
                *p = 0;
            h.field_20 = 3;
            PogoDbUpdateHistory(&h, L"_LTCG_");
        }
        if (PogoMasterFlag.value == 2 && PogoIncrementalAllowed.value)
            PogoDumpPGUReport();
        PogoDbCloseModule();
        PogoDbClose();
    }
}

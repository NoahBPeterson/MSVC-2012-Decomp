// Lists symbols via the listing callback table when symbol listing is enabled.
#include "context.h"
struct tagSYMBOL;

struct tagMOD {
    char pad_00[0x394];
    int flags; // 0x394
};

struct tagListFuncTable {
    int pad_00;
    int pad_04;
    void (__fastcall *listSymbols)(); // 0x08
};

tagSYMBOL *__fastcall LiPrintSegEnd(tagSYMBOL *seg);

// @ 0x1019ef20 forced 0,2/1
void __fastcall LiListSymbols()
{
    if (tlsContext.module->flags & 1) {
        tlsContext.tls_98a4->listSymbols();
        tlsContext.segment = LiPrintSegEnd(tlsContext.segment);
    }
}

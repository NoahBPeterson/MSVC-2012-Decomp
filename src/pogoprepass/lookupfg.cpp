// Looking up and reading a flow graph for a symbol.
#include "fesymbol.h"

extern "C" {
    __declspec(dllimport) void *__stdcall PogoDbGetLastFG();
    __declspec(dllimport) void __stdcall PogoDbSetLastFG(void *fg);
    __declspec(dllimport) void *__stdcall PogoDbReadFlowGraphInfo();
}

struct tagPGDFUNCRECORD;
struct tagPGDFLOWGRAPHINFO;
struct tagFLOWGRAPH;

#pragma pack(push, 1)
struct PGDInfo {
    char field_0[0x50];
    tagPGDFUNCRECORD *funcRecord;   // 0x50
    void *lastFG;                   // 0x54: the database's flow-graph position for this function
};

struct SymbolPogo {
    char field_0[0x9e];
    PGDInfo *pgd;                   // 0x9e
};

#pragma pack(pop)

tagFLOWGRAPH *__fastcall PogoPrepReadFG();

// @ 0x10218f70 forced frame align pad
int __fastcall PogoPrepLookupFG(tagSYMBOL *sym, tagFLOWGRAPH **fgOut,
                               tagPGDFUNCRECORD **recOut, tagPGDFLOWGRAPHINFO **infoOut)
{
    SymbolPogo *pogo = (SymbolPogo *)sym->field_58_callgraphnode;
    if (!pogo->pgd->funcRecord)
        return 0;
    void *last = PogoDbGetLastFG();
    PogoDbSetLastFG(pogo->pgd->lastFG);
    *recOut = pogo->pgd->funcRecord;
    *fgOut = PogoPrepReadFG();
    *infoOut = (tagPGDFLOWGRAPHINFO *)PogoDbReadFlowGraphInfo();
    PogoDbSetLastFG(last);
    return 1;
}

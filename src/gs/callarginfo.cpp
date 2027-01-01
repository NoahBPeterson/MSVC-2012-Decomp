// Finds the parameter-pointer GS info record matching a given argument index.
#include "bottomup.h"
struct tagPARAMPTRGSINFO {
    unsigned short bits; // 0x00
    unsigned short pad_02;
};


struct SymInfo {
    char pad_00[0x50];
    BottomUpInformation bui; // 0x50
};

struct tagSYMBOL {
    char pad_00[0x58];
    SymInfo *info; // 0x58
};

// @ 0x1009b2f0 forced 0,1,4,6,3,5,2; counts entry=1000 bi@9.0=0:0:0 fill; speed off
tagPARAMPTRGSINFO *__fastcall GSOptGetCallArgumentInfo(tagSYMBOL *sym, int argIdx)
{
    SymInfo *info = sym->info;
    tagPARAMPTRGSINFO *infos = info->bui.get_ipParamPtrGSInfo();
    for (int i = 0; ; ++i) {
        if (i >= sym->info->bui.get_ipParamPtrGSInfoCount())
            return 0;
        if ((infos[i].bits & 0x1f) == argIdx)
            return &infos[i];
    }
}

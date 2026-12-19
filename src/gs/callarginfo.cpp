// Finds the parameter-pointer GS info record matching a given argument index.
struct tagPARAMPTRGSINFO {
    unsigned short bits; // 0x00
    unsigned short pad_02;
};

class BottomUpInformation {
public:
    tagPARAMPTRGSINFO *get_ipParamPtrGSInfo();
    unsigned char get_ipParamPtrGSInfoCount();
};

struct SymInfo {
    char pad_00[0x50];
    BottomUpInformation bui; // 0x50
};

struct tagSYMBOL {
    char pad_00[0x58];
    SymInfo *info; // 0x58
};

// @ 0x1009b2f0 open 93% layout: whole body; compiler peels the first get_ipParamPtrGSInfoCount check and uses add ecx, 0x50 instead of lea ecx, [ecx+0x50]
tagPARAMPTRGSINFO *__fastcall GSOptGetCallArgumentInfo(tagSYMBOL *sym, int argIdx)
{
    tagPARAMPTRGSINFO *infos = sym->info->bui.get_ipParamPtrGSInfo();
    for (int i = 0; i < sym->info->bui.get_ipParamPtrGSInfoCount(); i++) {
        if ((infos[i].bits & 0x1f) == argIdx)
            return &infos[i];
    }
    return 0;
}

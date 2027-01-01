// build: ltcg /Ob1
#include "fesymbol.h"
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, Ltcg;

struct tagCONSTPARAMINFO {
    unsigned char param;
    char field_1[23];
};
struct tagMEMREFALIGNPARAMINFO {
    unsigned char param, alignment;
};
struct tagCALLGRAPHNODE {
    char field_0[0x28];
    tagCONSTPARAMINFO *constants;
    int field_2c;
    tagMEMREFALIGNPARAMINFO *alignments;
};
#pragma pack(push, 1)
#pragma pack(pop)

// As in param_queries.cpp, expose the registers preserved by the entry checks.
int WpaEntryMightBeTrackable(tagSYMBOL *sym)
{
    if (!sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    return !(sym->flags & 0x2400);
}

int WpaEntryIsTrackable(tagSYMBOL *sym)
{
    return Ltcg.value ? WpaEntryMightBeTrackable(sym) : 0;
}

tagMEMREFALIGNPARAMINFO *WpaEntryMemRefAlignParamInfo(tagSYMBOL *sym)
{
    return sym->entry ? sym->entry->alignments : 0;
}

// @ 0x10108800 forced 0,2,3,4,5,8,6,9,11,12,13,7,10,1
int WpaWpaParamHasKnownMemRefAlign(unsigned param, tagSYMBOL *sym, unsigned char *index)
{
    if (PogoMasterFlag.value == 1)
        return 0;
    if (!WpaEntryIsTrackable(sym))
        return 0;
    if (param == 0xff)
        return 0;
    tagMEMREFALIGNPARAMINFO *table = WpaEntryMemRefAlignParamInfo(sym);
    if (table) {
        unsigned char i = 0;
        while (table[i].param != param && table[i].param)
            ++i;
        if (table[i].param == param) {
            *index = i;
            return 1;
        }
    }
    return 0;
}

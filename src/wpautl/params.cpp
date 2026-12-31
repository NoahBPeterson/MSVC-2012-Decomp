// Parameter summaries attached to whole-program call graph entries.
#include "func.h"
#include "paraminfo.h"
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
char *getmem(unsigned pool, unsigned size);

struct tagBV;
struct tagWPARANGEDESC;

struct tagCONSTPARAMINFO {
    unsigned char param;
    unsigned char field_1[23];
};

struct tagCONSTGLOBINFO {
    unsigned char field_0[24];
};

struct tagMEMREFALIGNPARAMINFO {
    unsigned char param;
    unsigned char field_1;
};

struct tagWPARANGEPARAMINFO {
    unsigned char param;
    tagWPARANGEDESC *range;
};

struct tagCALLGRAPHNODE {
    unsigned char field_0[0x28];
    tagCONSTPARAMINFO *constParams;
    tagCONSTGLOBINFO *constGlobals;
    tagMEMREFALIGNPARAMINFO *alignments;
    tagWPARANGEPARAMINFO *ranges;
    tagBV *restrictParams;
    tagBV *almostRestrictParams;
};

struct tagSYMBOL {
    unsigned char field_0[0x58];
    tagCALLGRAPHNODE *entry;
};

tagCALLGRAPHNODE *WpaChkEntryCG(tagSYMBOL *sym);

// @ 0x10107070 exact
tagCONSTPARAMINFO *WpaEntryConstParamInfo(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *entry = sym->entry;
    if (!entry)
        return 0;
    return entry->constParams;
}

// @ 0x101070d0 exact
tagCONSTGLOBINFO *WpaEntryConstGlobInfo(tagSYMBOL *sym)
{
    return sym->entry ? sym->entry->constGlobals : 0;
}

// @ 0x101080f0 exact
tagMEMREFALIGNPARAMINFO *WpaEntryMemRefAlignParamInfo(tagSYMBOL *sym)
{
    return sym->entry ? sym->entry->alignments : 0;
}

// @ 0x100ce7b0 exact
tagWPARANGEPARAMINFO *WpaEntryRangeParamInfo(tagSYMBOL *sym)
{
    return sym->entry ? sym->entry->ranges : 0;
}

// @ 0x10138700 forced 0,1,3,4,2
tagBV *WpaEntryRestrictParamInfo(tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 || !sym->entry)
        return 0;
    return sym->entry->restrictParams;
}

// @ 0x10138520 exact
tagBV *WpaEntryAlmostRestrictParamInfo(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *entry = WpaChkEntryCG(sym);
    return entry ? entry->almostRestrictParams : 0;
}

// @ 0x1019e9c0 forced 0,3,4,1,2
tagWPARANGEDESC *WpaGetRangeParameterInfo(tagWPARANGEPARAMINFO *ranges, int param)
{
    int i = 0;
    while (ranges[i].param && ranges[i].param != param)
        ++i;
    return ranges[i].range;
}

// @ 0x101ad610 exact
void WpaClearConstParamInfo(unsigned char index, tagCONSTPARAMINFO *info)
{
    if (PogoMasterFlag.value != 1)
        info[index].param = 0xff;
}

// @ 0x101accb0 exact
void WpaClearMemRefAlignParamInfo(unsigned char index, tagMEMREFALIGNPARAMINFO *info)
{
    if (info && PogoMasterFlag.value != 1)
        info[index].param = 0xff;
}

// @ 0x101b3db0 exact
void WpaClearEntryConstParamInfo(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *entry = sym->entry;
    if (entry)
        entry->constParams = (tagCONSTPARAMINFO *)getmem(5, sizeof(tagCONSTPARAMINFO));
}

// @ 0x101377b0 exact
void WpaClearEntryConstGlobInfo(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *entry = sym->entry;
    if (entry)
        entry->constGlobals = (tagCONSTGLOBINFO *)getmem(5, sizeof(tagCONSTGLOBINFO));
}

// @ 0x101b3dd0 exact
void WpaClearEntryMemRefAlignParamInfo(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *entry = sym->entry;
    if (entry)
        entry->alignments = (tagMEMREFALIGNPARAMINFO *)getmem(5, sizeof(tagMEMREFALIGNPARAMINFO));
}


// @ 0x101016f0 forced 0,3,4,1,2
tagWPAPARAMINFO *WpaFindMemorizedParamInfo(tagFUNC *func, tagSYMBOL *sym)
{
    tagWPAPARAMINFO *info = func->params;
    while (info && info->symbol != sym)
        info = info->next;
    return info;
}

// @ 0x101016d0 forced 0,3,4,1,2
int WpaCodeGenParamIsRestrict(tagFUNC *func, tagSYMBOL *sym)
{
    tagWPAPARAMINFO *info = WpaFindMemorizedParamInfo(func, sym);
    return info && info->isRestrict;
}

// The compiled function does not use its third argument.
// @ 0x101016b0 forced 0,3,4,1,2
int WpaCodeGenParamIsConst(tagFUNC *func, tagSYMBOL *sym, tagCONSTPARAMINFO **)
{
    tagWPAPARAMINFO *info = WpaFindMemorizedParamInfo(func, sym);
    if (!info || !info->constant)
        return 0;
    return 1;
}

// @ 0x101a30a0 exact
void WpaClearRangeParamInfo(unsigned char param, tagWPARANGEPARAMINFO *ranges)
{
    unsigned i = 0;
    if (PogoMasterFlag.value != 1) {
        while (ranges[i].param && ranges[i].param != param)
            ++i;
        ranges[i].range = 0;
    }
}

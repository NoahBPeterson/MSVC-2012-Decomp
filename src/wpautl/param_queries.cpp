// build: ltcg /Ob1
#include "fesymbol.h"
#include "tuple.h"

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, PogoMasterFlag;
struct tagBV;
struct tagWPARANGEDESC;
struct tagWPARANGEPARAMINFO {
    unsigned char param;
    tagWPARANGEDESC *range;
};
struct tagCALLGRAPHNODE {
    char field_0[0x38];
    tagBV *restrictParams;
    tagBV *almostRestrictParams;
    char field_40[0xbc];
    unsigned char visitFlags;
};
#pragma pack(push, 1)
#pragma pack(pop)

unsigned char SbvTestBit(tagBV *, unsigned long);
tagWPARANGEPARAMINFO *WpaEntryRangeParamInfo(tagSYMBOL *);

// Keep the helpers from entries.cpp, symbols.cpp and params.cpp visible to LTCG:
// the caller keeps the symbol and parameter number in ecx and edx across them.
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

int WpaEntryIsInWPAScope(tagSYMBOL *sym)
{
    if (!Ltcg.value || !sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    unsigned storage = (sym->attributes >> 5) & 15;
    return storage == 5 || storage == 3;
}

tagCALLGRAPHNODE *WpaChkEntryCG(tagSYMBOL *sym)
{
    if (Ltcg.value && WpaEntryIsInWPAScope(sym))
        return sym->entry;
    return 0;
}

tagBV *WpaEntryAlmostRestrictParamInfo(tagSYMBOL *sym)
{
    tagCALLGRAPHNODE *entry = WpaChkEntryCG(sym);
    return entry ? entry->almostRestrictParams : 0;
}

tagBV *WpaEntryRestrictParamInfo(tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 || !sym->entry)
        return 0;
    return sym->entry->restrictParams;
}

// @ 0x10137a90 exact
int WpaEntryParamIsAlmostRestrict(tagSYMBOL *sym, int param)
{
    tagBV *params = WpaEntryAlmostRestrictParamInfo(sym);
    if (params && SbvTestBit(params, param))
        return 1;
    return 0;
}

// @ 0x10137da0 exact
int WpaWpaParamIsRestrict(tagSYMBOL *sym, unsigned char param)
{
    if (PogoMasterFlag.value != 1 && WpaEntryIsTrackable(sym)) {
        tagBV *params = WpaEntryRestrictParamInfo(sym);
        if (params)
            return SbvTestBit(params, param);
    }
    return 0;
}

// @ 0x100ced20 forced 0,1,2,3,4,6,7,5
int WpaCallIsUnvisited(Tuple *call)
{
    if (call->kind == 0xe) {
        tagSYMBOL *sym = Tuple::GetCallFeSym(call);
        if (sym && WpaEntryIsTrackable(sym) && sym->entry && !(sym->entry->visitFlags & 0xc))
            return 1;
    }
    return 0;
}

// @ 0x10138a30 forced 0,1,2,11,12,3,6,4,7,9,10,5,8; reg _i bl
int WpaWpaParamHasRange(unsigned param, tagSYMBOL *sym, unsigned char *index)
{
    if (PogoMasterFlag.value == 1 || !WpaEntryIsTrackable(sym))
        return 0;
    tagWPARANGEPARAMINFO *ranges = WpaEntryRangeParamInfo(sym);
    if (!ranges)
        return 0;
    unsigned char i = 0;
    while (ranges[i].param != param && ranges[i].param)
        ++i;
    int hasRange;
    if (ranges[i].param == param) {
        *index = i;
        hasRange = ranges[i].range != 0;
    } else {
        hasRange = 0;
    }
    return hasRange;
}

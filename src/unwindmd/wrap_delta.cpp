#include "unwind.h"
#include "context.h"
struct RegisterInfo {
    char field_0[0x2c];
    unsigned bit;
    char field_30[0x34];
};
extern const unsigned long RegAttrib[];
tagUWLIST *UWGetSaveItem(unsigned long);
tagWRAPRGN *UWCreateNewWrapRegion(tagWRAPRGN *, tagFUNCLOC *, long, int);

// @ 0x10198450 forced 0,1,2,3,5,6,8,9,4,7
tagWRAPRGN *UWCreateWrapRegionDelta(tagWRAPRGN *parent, long delta, tagFUNCLOC *start, long mask)
{
    mask |= delta;
    tagWRAPRGN *region = UWCreateNewWrapRegion(parent, start, mask, 0);
    for (unsigned long reg = 1; reg <= 0x9f; reg = reg == 16 ? 0x90 : reg + 1) {
        if ((RegAttrib[reg] & 3) != 1)
            continue;
        unsigned bank = reg > 16 ? 16 : 0;
        CContext *state = &tlsContext;
        __assume(state != 0);
        unsigned bit = ((RegisterInfo *&)state->registers)[reg].bit + bank;
        if (delta & (1u << bit)) {
            tagUWLIST *code = (tagUWLIST *)getmem(0, sizeof(tagUWLIST));
            *code = *UWGetSaveItem(reg);
            code->next = region->codes;
            region->codes = code;
            region->slots += code->slots;
        }
    }
    region->field_24 = delta;
    return region;
}

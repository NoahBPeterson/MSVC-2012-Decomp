// Lifetime ranges: the def/use positions of a value.
#include "fleet/ncolor_s003.h"

struct tagNCOLLIFETIME {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    tagNCOLTUPNUMLIST *defUse;                                // 0x14
    tagNCOLTUPNUMLIST *lastUse;                               // 0x18
};

// Does the single use immediately follow the single def?
// @ 0x10222550 exact
int NColSDSULife(tagNCOLLIFETIME *life)
{
    if (life->lastUse && life->lastUse->next == 0 && life->defUse && life->defUse->next == 0)
        return life->defUse->position + 1 == life->lastUse->position;
    return 0;
}

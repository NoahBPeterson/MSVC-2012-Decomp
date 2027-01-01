// build: ltcg /Ob1
// Whether a global is a candidate for buffer-overrun coloring.
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
#include "fesymbol.h"
#include <string.h>

// The real body (sym/promote.cpp), here so the linked build sees that it leaves ecx alone.
__declspec(noinline) unsigned char FeSymIsReadOnly(tagSYMBOL *sym)
{
    tagSYMBOL *seg = sym->segment;
    if (!seg || (seg->attributes_52 && (seg->attributes_52 & 0x80000000)))
        return 0;
    unsigned char kind = seg->segmentKind_4c;
    return kind == 0 || kind == 4 || kind == 0x1b || kind == 0x20 ||
           kind == 0x1f || kind == 5 || kind == 0x23;
}

// @ 0x101c6d00 exact
int GlobalIsUnsafeCandidate(tagSYMBOL *sym)
{
    unsigned char kind = sym->field_3f >> 1 & 7;
    if (kind == 2 || kind == 6) {
        unsigned char c = sym->field_35;
        if ((c == 0 || c == 0x24) && !(sym->flags & 0x1400000) && !FeSymIsReadOnly(sym)) {
            const char *name = (const char *)sym->name;
            if (!name || strncmp(name, "___@@_PchSym_", 13))
                return 1;
        }
    }
    return 0;
}

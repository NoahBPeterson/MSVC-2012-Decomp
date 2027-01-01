#include "fesymbol.h"
#pragma pack(push, 1)
#pragma pack(pop)

// @ 0x101204e0 forced 0,2,3,4,20,21,22,26,27,5,6,11,12,13,14,15,16,17,19,23,24,7,8,9,10,1,18/25
int ModDontMergeSymbol(tagSYMBOL *s)
{
    if (!s->name)
        return 1;
    switch (s->kind) {
    case 1:
        if ((s->attributes & 0x1e0) == 0x80)
            return 1;
        if ((s->flags & 0x200000) && (s->flags & 0x1000000))
            return 1;
        break;
    case 3:
        return 1;
    case 4:
        if ((s->attributes & 0x1e0) == 0x60)
            return 1;
        break;
    case 9:
        switch (s->segmentKind_4c_c) {
        case 0: case 9: case 14: case 16: case 18: case 19: case 20:
        case 26: case 27: case 32:
            return 1;
        }
        if (((s->flags_52 & 0xa00) && s->segmentKind_4c_c == 4) || s->field_4b == 7)
            return 1;
    }
    return 0;
}

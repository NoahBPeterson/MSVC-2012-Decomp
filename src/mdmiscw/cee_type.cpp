#include "tuple.h"

// @ 0x101b3a20 forced 0,1,7,19,8,10,11,12,16,13,15,2,6,14,17,18,9/3,4,5
int WvmWriteCEEType(unsigned char *out, int, TupleType type)
{
    int index = type.GetIndex();
    if (index > 8) {
        switch (index) {
        case 10: *out = 9; break;
        case 12: *out = 11; break;
        case 13: *out = 12; break;
        default: *out = 13; break;
        }
    } else if (index == 8) {
        *out = 7;
    } else switch (index) {
    case 1: *out = 4; break;
    case 2: *out = 6; break;
    case 4: *out = 8; break;
    case 6: *out = 10; break;
    default: *out = 5; break;
    }
    return 1;
}

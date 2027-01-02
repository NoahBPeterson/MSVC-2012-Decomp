// Counting the high (leading) zero bits of a tuple's small integer value.
#include "tuple.h"

// @ 0x10142920 forced 0,1,2,10,12,13,14,15,27,28,3,4,6,22,26,25,7,8,9,11,24,5,16,18,19,20,21,17,23
int __fastcall SzoHiZeros(Tuple *t)
{
    unsigned __int64 value = *(unsigned __int64 *)&t->field_28;
    int count = 0;
    switch ((unsigned short)t->type.bits & 0xfff) {
    case 1: {
        unsigned v = (unsigned char)value;
        if (!v) return 8;
        for (; !(v & 0x80); v += v) ++count;
        break;
    }
    case 2: {
        unsigned v = (unsigned short)value;
        if (!v) return 16;
        for (; !(v & 0x8000); v += v) ++count;
        break;
    }
    case 4: {
        unsigned v = (unsigned)value;
        if (!v) return 32;
        for (; !(v & 0x80000000); v += v) ++count;
        break;
    }
    case 8:
        if (!value) return 64;
        for (; !(value & 0x8000000000000000); value <<= 1) ++count;
        break;
    }
    return count;
}

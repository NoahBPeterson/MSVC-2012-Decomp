// Reading element types out of a signature.
#include "fleet/lowerw_s007.h"

// @ 0x101b0f30 forced 0,2,3/1
int __fastcall WvmCorsigCompressedDataSize(unsigned char *p)
{
    int n = 0;
    unsigned char c = *p;
    if (c & 0x80) {
        int hi = c & 0xc0;
        n = (hi != 0x80);
        return n * 2 + 2;
    }
    return n + 1;
}

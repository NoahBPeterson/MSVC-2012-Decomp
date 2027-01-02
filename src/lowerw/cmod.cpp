// CORSIG custom-modifier helpers in lowerw.obj.
// build: ltcg
#include "corsig.h"
#include "fleet/lowerw_s007.h"

// The compressed-integer size helper lives in this translation unit so that the
// whole-program link knows it leaves EDX alone; that keeps the signature pointer
// live in EDX across the call, as in the original.
__declspec(noinline) int __fastcall WvmCorsigCompressedDataSize(unsigned char *p)
{
    unsigned char c = *p;
    if ((signed char)c < 0)
        return ((c & 0xc0) != 0x80) ? 3 : 2;
    return 1;
}

// @ 0x101b0f00 forced 0,1,2,4,3
unsigned char *__fastcall WvmCorsigSkipCMod(tagCORSIG *sig)
{
    unsigned char n = *(unsigned char *)sig;
    unsigned char *p = sig->data;
    if (!n)
        return p;
    do {
        unsigned char c = *p;
        if (c != 0x20 && c != 0x1f)
            return p;
        int step = WvmCorsigCompressedDataSize(p + 1) + 1;
        p += step;
        n = (unsigned char)(n - step);
    } while (n);
    return p;
}

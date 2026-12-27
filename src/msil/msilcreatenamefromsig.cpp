// build: ltcg /Ob1
// Writes a signature as hex digits, cut short with a running counter appended when the buffer is too small.
#include "staticvalue.h"

__declspec(noinline) int MSIL_itoa_Hex(char *const buf, unsigned char v)
{
    unsigned char hi = v >> 4;
    if (hi < 10) hi += '0'; else hi += 'A';
    buf[0] = hi;
    v &= 0xf;
    if (v < 10) v += '0'; else v += 'A';
    buf[1] = v;
    buf[2] = 0;
    return 2;
}
// @ 0x101fce40 exact
void MSILCreateNameFromSig(char *const buf, unsigned long size, const unsigned char *sig, unsigned long len)
{
    static StaticValue<unsigned short> g_10304050;                  // the number of the next truncated name
    int truncated = 0;
    char *p = buf;
    if (size <= len * 2 + 1) {
        len = (size >> 1) - 6;
        truncated = 1;
    }
    for (; len; len--) {
        MSIL_itoa_Hex(p, *sig);
        p += 2;
        sig++;
    }
    if (truncated) {
        MSIL_itoa_Hex(p, ((unsigned char *)&g_10304050.value)[0]);
        p += 2;
        MSIL_itoa_Hex(p, ((unsigned char *)&g_10304050.value)[1]);
        p += 2;
        g_10304050.value++;
    }
    *p = 0;
}

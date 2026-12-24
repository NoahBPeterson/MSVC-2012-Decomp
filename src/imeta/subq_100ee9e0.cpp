// build: /GS /Zc:wchar_t-
// Converts one compressed signature to its managed form and copies it out.
#include "metadata.h"

unsigned long __fastcall IMetaConvertToManagedType(const unsigned char *sig, unsigned long *used,
                                                   unsigned long cb, unsigned char *out);

// @ 0x100ee9e0 forced 0,3,4,5,6,7,11,8/1,2,10,9; reg _cb$1 ebx; reg _sig$1 edi; reg _left$1 edi
unsigned long __fastcall IMetaGetManagedSignature(const unsigned char *sig, unsigned long cb, unsigned char *out)
{
    unsigned long value = 0;
    unsigned long count = 0;
    unsigned long n = CorSigUncompressData(sig, &value);
    unsigned long flags = value;
    int convention = flags & 0xf;
    if (convention > 0) {
        __assume(convention != 0);          // keeps the two tests apart
        if (convention <= 4)
            flags &= 0xf0;
    }
    unsigned long written = CorSigCompressData(flags, out);
    unsigned long used = CorSigUncompressData(sig + n, &count);
    value = n + used;
    VERIFY_AT(0xd0b, value <= cb);
    unsigned char *at = out + written;
    unsigned long left = count;             // read after `at` was computed
    written += CorSigCompressData(left, at);
    written += IMetaConvertToManagedType(sig, &value, cb, out + written);
    for (; left; --left)
        written += IMetaConvertToManagedType(sig, &value, cb, out + written);
    VERIFY_AT(0xd17, value == cb);
    return written;
}

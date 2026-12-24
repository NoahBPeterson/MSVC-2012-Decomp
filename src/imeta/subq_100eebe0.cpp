// IMetaConvertToManagedType from imeta.obj: converts one .NET signature element at
// sig[*pos] into its managed form in out; returns the number of bytes written.
// No 2005 source for it; the shape below is read off the disassembly.
#include <string.h>

unsigned long __fastcall IMetaSkipSigModifier(const unsigned char *sig, unsigned long len);
unsigned long __fastcall IMetaSkipSubSignature(const unsigned char *sig, unsigned long len);

// @ 0x100eebe0 forced 0,1,6,2,3,4,7,8,9/5; prio _len$1 first; prio _rest$1 first; reg _rest$1 edi; reg _len$1 ebx; reg _cur$3 edx; reg _sig$1#3 eax; reg _pos$1#2 edx; reg _pos$1#3 edx; reg _pos$1#4 esi; reg t181 ecx; reg t180 cl; reg _out$1 eax; reg t184 ecx
unsigned long __fastcall IMetaConvertToManagedType(const unsigned char *sig, unsigned long *pos,
                                                   unsigned long len, unsigned char *out)
{
    unsigned long cur = *pos;
    cur += IMetaSkipSigModifier(sig + cur, len);
    unsigned long n, written, at, end, rest;        // `rest` last: it is the base in `rest + at`
    const unsigned char *p = &sig[cur];
    switch (*p) {
    case 0xf:       // PTR, BYREF or SZARRAY: the prefix byte, then the element type
    case 0x10:
    case 0x1d:
        *out = *p;
        ++cur;
        *pos = cur;
        written = IMetaConvertToManagedType(sig, pos, len, out + 1) + 1;
        return written;
    default:
        n = IMetaSkipSubSignature(p, len - cur);
        at = cur;
        memcpy(out, sig + at, n);
        *pos = at + n;
        return n;
    case 0x14:      // ARRAY: the prefix byte, the element type, then the shape
        rest = IMetaSkipSubSignature(p, len - cur) - 1;
        *out = sig[cur++];
        *pos = cur;
        written = IMetaConvertToManagedType(sig, &cur, len, out + 1) + 1;
        // volatile: the position is read before `cur` is
        end = *(volatile unsigned long *)pos;
        at = cur;
        rest += end - at;
        memcpy(out + written, sig + at, rest);
        *pos = rest + at;
        return rest + written;
    }
}

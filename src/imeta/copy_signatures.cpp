// build: ltcg /GS /Ob1 /Zc:wchar_t-
// Copying signatures from one metadata scope to another (imeta.obj). *used counts the bytes written so far.
#include "metadata.h"

unsigned long IMetaCopySigToken(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                                const unsigned char *out, unsigned long size, unsigned long *used);
unsigned long IMetaCopyTypeSig(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                               const unsigned char *out, unsigned long size, unsigned long *used);

// The bodies of compressed.cpp: with them the link knows that the address of a count is not kept, and holds it in
// a register over later calls.
// The linked decoder does not use the available length.
long CorSigUncompressData(const unsigned char *p, unsigned long, unsigned long *value, unsigned long *size)
{
    long status = 0;
    unsigned char first = p[0];
    if (!(first & 0x80)) {
        *value = first;
        *size = 1;
    } else if ((first & 0xc0) == 0x80) {
        *value = ((first & 0x3f) << 8) | p[1];
        *size = 2;
    } else if ((first & 0xe0) == 0xc0) {
        unsigned long n = ((first & 0x1f) << 8) | p[1];
        n = (n << 8) | p[2];
        *value = (n << 8) | p[3];
        *size = 4;
    } else {
        *value = 0;
        *size = 0;
        status = 0x80131192;
    }
    return status;
}

__declspec(noinline) unsigned long CorSigUncompressData(const unsigned char *p, unsigned long *value)
{
    unsigned long size = 0;
    if (CorSigUncompressData(p, ~0ul, value, &size) < 0) {
        *value = 0;
        return ~0ul;
    }
    return size;
}

// @ 0x101eeb70 exact
unsigned long IMetaCopySigModifier(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                                   const unsigned char *out, unsigned long size, unsigned long *used)
{
    unsigned long data = 0;
    unsigned long n = CorSigUncompressData(sig, &data);
    if (data & 0x40) {
        unsigned long at = *used;
        memcpy((void *)(out + at), sig, n);
        *used = at + n;
        VERIFY_AT(0xab9, n <= size);
        return IMetaCopySigModifier(to, from, sig + n, out, size - n, used) + n;
    }
    if (data == ELEMENT_TYPE_CMOD_REQD || data == ELEMENT_TYPE_CMOD_OPT) {
        unsigned long at = *used;
        memcpy((void *)(out + at), sig, n);
        *used = at + n;
        n += IMetaCopySigToken(to, from, sig + n, out, size - n, used);
        VERIFY_AT(0xacd, n <= size);
        return IMetaCopySigModifier(to, from, sig + n, out, size - n, used) + n;
    }
    return 0;
}

// @ 0x101eeae0 forced frame align pad
unsigned long IMetaCopySig(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                           const unsigned char **out, unsigned long size, unsigned long *used)
{
    unsigned char buffer[2000];
    VERIFY_AT(0xb9d, size <= 1000);
    *used = 0;
    VERIFY_AT(0xba3, IMetaCopyTypeSig(to, from, sig, buffer, size, used) == size);
    *out = (unsigned char *)getmem(8, *used);
    memcpy((void *)*out, buffer, *used);
    return size;
}

// @ 0x101ee8d0 open 95% regalloc: with `frame align pad`, `n` and `left` first and in esi, sig in esi, at in edi and used in ebx, one instruction is left: the load of count into `left`, which the original has after the return type's copy (where sig is read from memory all the same), ours before the test of convention; a loop over `count` itself puts the load there, but then sig stays in esi over that copy
unsigned long IMetaCopyMethodSig(tagCILMETASCOPE *to, tagCILMETASCOPE *from, const unsigned char *sig,
                                 const unsigned char **out, unsigned long size, unsigned long *used)
{
    unsigned char buffer[2000];
    unsigned long convention = 0;
    unsigned long count;
    VERIFY_AT(0xbb4, size <= 1000);
    *used = 0;
    unsigned long at = CorSigUncompressData(sig, &convention);
    count = CorSigCompressData(convention, buffer);
    *used = count;
    if (convention & 0x10) {                    // generic: the number of type parameters
        at += CorSigUncompressData(sig + at, &convention);
        *used = CorSigCompressData(convention, buffer + count) + count;
    }
    if (convention == 10) {                     // instantiation
        at += CorSigUncompressData(sig + at, &count);
        *used += CorSigCompressData(10, buffer + *used);
        while (count--)
            at += IMetaCopyTypeSig(to, from, sig + at, buffer, size - at, used);
    }
    at += CorSigUncompressData(sig + at, &count);
    *used += CorSigCompressData(convention, buffer + *used);
    unsigned long left = count;
    if (convention != 7)                        // local variables have no return type
        at += IMetaCopyTypeSig(to, from, sig + at, buffer, size - at, used);
    for (; left; left--)
        at += IMetaCopyTypeSig(to, from, sig + at, buffer, size - at, used);
    VERIFY_AT(0xbe0, at == size);
    *out = (unsigned char *)getmem(8, *used);
    memcpy((void *)*out, buffer, *used);
    return size;
}

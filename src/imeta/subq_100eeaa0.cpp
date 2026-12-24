// build: ltcg /Ob1 /Zc:wchar_t-
// IMetaSkipSubSignature (imeta.obj): the length of one type in a signature.
#include "imeta.h"
#define VERIFY_AT(line, ok) if (ok) ; else { assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", line); __assume(0); }

CorElementType IMetaPeekElementType(const unsigned char *, unsigned long, unsigned long *);
unsigned long CorSigUncompressToken(const unsigned char *, unsigned *);

// @ 0x100eeaa0 forced 0,1,34,35,38,2,3,4,5,6,7,8,9,21,31,30,25,32,33~,36/10,11,12,13,14,15,16,17,18,19,37,20,22,23,24,26,27,28,29
unsigned long __fastcall IMetaSkipSubSignature(const unsigned char *sig, unsigned long cb)
{
    unsigned long val;
    int et = IMetaPeekElementType(sig, cb, &val);
    unsigned long pos = val;
    pos += CorSigUncompressData(sig + pos, &val);
    VERIFY_AT(0x927, pos <= cb)
    if (!(et < 0xf || et == 0x18 || et == 0x19 || et == 0x16 || et == 0x1c)) {  // those have nothing behind them
        switch (et) {
        case ELEMENT_TYPE_PTR:
        case ELEMENT_TYPE_BYREF:
        case 0x1d:                                              // SZARRAY
            pos += IMetaSkipSubSignature(sig + pos, cb - pos);
            break;
        case ELEMENT_TYPE_VALUETYPE:
        case ELEMENT_TYPE_CLASS:
            pos += CorSigUncompressToken(sig + pos, (unsigned *)&val);
            break;
        case 0x1b:                                              // FNPTR: a method signature
            pos += CorSigUncompressData(sig + pos, &val);       // calling convention
            pos += CorSigUncompressData(sig + pos, &val);       // parameter count
            pos += IMetaSkipSubSignature(sig + pos, cb - pos);
            for (unsigned long k = val; k; k--)
                pos += IMetaSkipSubSignature(sig + pos, cb - pos);
            break;
        case 0x14:                                              // ARRAY: type, rank, sizes, lower bounds
            pos += IMetaSkipSubSignature(sig + pos, cb - pos);
            pos += CorSigUncompressData(sig + pos, &val);
            VERIFY_AT(0x962, val != 0)
            pos += CorSigUncompressData(sig + pos, &val);
            for (; val; val--) {
                unsigned long size;
                pos += CorSigUncompressData(sig + pos, &size);
            }
            pos += CorSigUncompressData(sig + pos, &val);
            for (unsigned long k = val; k; k--)
                pos += CorSigUncompressSignedInt(sig + pos, (int *)&val);
            break;
        case 0x15:                                              // GENERICINST: type, count, arguments
            pos += IMetaSkipSubSignature(sig + pos, cb - pos);
            pos += CorSigUncompressData(sig + pos, &val);
            for (unsigned long k = val; k; k--)
                pos += IMetaSkipSubSignature(sig + pos, cb - pos);
            break;
        case 0x13:                                              // VAR and MVAR: a number
        case 0x1e:
            pos += CorSigUncompressSignedInt(sig + pos, (int *)&val);
            break;
        default:
            VERIFY_AT(0x932, 0)
        }
    }
    VERIFY_AT(0x991, pos <= cb)
    return pos;
}

// The four decoders stand here with their bodies (imeta.cpp, queries.cpp, compressed.cpp): the link knows then that
// the address of `val` is not kept.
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

__declspec(noinline) unsigned long CorSigUncompressSignedInt(const unsigned char *pData, int *pInt)
{
    unsigned long value;
    unsigned long len = CorSigUncompressData(pData, &value);
    if (len == (unsigned long)-1)
        return len;
    unsigned long sign = value & 1;
    value >>= 1;
    __assume(sign <= 1); // Preserve the masked bit across the shift.
    if (sign) {
        if (len == 1) value |= 0xffffffc0;
        else if (len == 2) value |= 0xffffe000;
        else value |= 0xf0000000;
    }
    *pInt = (int)value;
    return len;
}

extern const unsigned g_tkCorEncodeToken[];
__declspec(noinline) unsigned long CorSigUncompressToken(const unsigned char *sig, unsigned *token)
{
    unsigned long encoded;
    unsigned long size = CorSigUncompressData(sig, &encoded);
    *token = (encoded >> 2) | g_tkCorEncodeToken[encoded & 3];
    return size;
}

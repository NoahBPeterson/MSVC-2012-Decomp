// build: ltcg /GS /Ob1 /Zc:wchar_t-
// IMetaGetSigInfo (imeta.obj): takes a method signature apart.
#include "imeta.h"
#define VERIFY_AT(line, ok) if (ok) ; else { assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", line); __assume(0); }

struct tagCORSIG {
    unsigned long size;
    unsigned char data[1];
};

int __fastcall sub_101ee7c0(unsigned long);
unsigned long __fastcall IMetaSkipSigModifier(const unsigned char *, unsigned long);
unsigned long __fastcall IMetaSkipSubSignature(const unsigned char *, unsigned long);
unsigned long __fastcall IMetaGetTypeSig(const unsigned char *, unsigned long, tagCORSIG **, int);
int __fastcall IMetaConvertCorElemType(tagCILMETASCOPE *, const unsigned char *, unsigned long,
    unsigned *, unsigned *, int *);

// @ 0x100ee8b0 forced 0,1,3,4,5,10,21,22,23,24,25,26,27,28,29,30,32,35,6,7,8,31,33/2,34,9,11,12,15,16,19,13,14,17,18,20; shrinkwrap off; reg _total$1 esi; reg _remaining$1 edi; reg _count$1 ebx; reg _sig$1 ebx; reg _hasThis$1 eax; reg _type$1 edi; prio _count$1 first
unsigned long __fastcall IMetaGetSigInfo(tagCILMETASCOPE *scope, const unsigned char *p,
    unsigned long remaining, unsigned *pElem1, unsigned *pElem2, tagCORSIG **ppSigOut,
    unsigned *pCallConv, int *pParamCount, int *pHasThis, int pool, int *pFlagsOut)
{
    unsigned long sig = 0;
    unsigned long typeParams = 0;
    unsigned long count;
    unsigned long total = CorSigUncompressData(p, &sig);
    VERIFY_AT(0xd28, total <= remaining)
    remaining -= total;
    if (pCallConv)
        *pCallConv = sub_101ee7c0(sig & 0xf);
    unsigned long hasThis = ((unsigned char)sig >> 5) & 1;
    if (pHasThis)
        *pHasThis = hasThis;
    if (sig & 0x10) {
        unsigned long n = CorSigUncompressData(p + total, &typeParams);
        VERIFY_AT(0xd37, n <= remaining)
        total += n;
        remaining -= n;
    }
    if (sig == 0xa) {
        unsigned long n = CorSigUncompressData(p + total, &count);
        VERIFY_AT(0xd40, n <= remaining)
        total += n;
        remaining -= n;
        while (count--) {
            n = IMetaSkipSigModifier(p + total, remaining);
            VERIFY_AT(0xd48, n <= remaining)
            total += n;
            remaining -= n;
            n = IMetaSkipSubSignature(p + total, remaining);
            VERIFY_AT(0xd4d, n <= remaining)
            total += n;
            remaining -= n;
        }
    }
    {
        unsigned long n = CorSigUncompressData(p + total, &count);
        VERIFY_AT(0xd55, n <= remaining)
        total += n;
        remaining -= n;
        if (pParamCount) {
            int extra = hasThis != 0;
            __assume(extra <= 1);               // keeps the sum in the original's order: the count, then the flag
            *pParamCount = count + extra;
        }
    }
    if (sig != 7) {
        tagCORSIG *retType;
        unsigned long n = IMetaGetTypeSig(p + total, remaining, &retType, pool);
        VERIFY_AT(0xd60, n <= remaining)
        total += n;
        tagCORSIG *type = retType;
        __assume(retType != 0);
        if (pElem1 && pElem2)
            IMetaConvertCorElemType(scope, type->data, type->size, pElem1, pElem2, pFlagsOut);
        if (ppSigOut)
            *ppSigOut = type;
    }
    return total;
}

// The bodies of compressed.cpp: with them the link knows that the address of `sig` is not kept, and holds it in a
// register over later calls.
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

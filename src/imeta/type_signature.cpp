// build: /Zc:wchar_t-
#include "corsig.h"
#include "imeta.h"

char *getmem(unsigned, unsigned);
int IMetaFindPinnedInSigModifier(const unsigned char *, unsigned long, const unsigned char **, unsigned long *);
unsigned long IMetaSkipSigModifier(const unsigned char *, unsigned long);
unsigned long IMetaSkipSubSignature(const unsigned char *, unsigned long);

// @ 0x100ee080 forced 0,2,3,5/1,4; prio total first; reg total ebx; reg t190 edx; reg t191 ecx; reg t192 ecx; reg pinSize ecx; speed off
unsigned long IMetaGetTypeSig(const unsigned char *sig, unsigned long size, tagCORSIG **out, int pool)
{
    const unsigned char *pinned;
    unsigned long pinSize;
    int hasPin = IMetaFindPinnedInSigModifier(sig, size, &pinned, &pinSize);
    unsigned long modifiers = IMetaSkipSigModifier(sig, size);
    const unsigned char *type = sig + modifiers;
    unsigned long total = modifiers + IMetaSkipSubSignature(type, size - modifiers);
    tagCORSIG *result = (tagCORSIG *)getmem(pool, total + sizeof(result->length));
    if (hasPin) {
        unsigned offset = pinned - sig;
        __assume(offset < size);
        memcpy(result->data, sig + offset, pinSize);
    } else
        pinSize = 0;
    unsigned long typeSize = total - modifiers;
    result->length = typeSize + pinSize;
    // The assertion computes the length again after writing the header.
    if (!(result->length = typeSize + *(volatile unsigned long *)&pinSize))
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\imeta.cpp", 0x9b0);
    memcpy(result->data + pinSize, type, result->length - pinSize);
    *out = result;
    return total;
}

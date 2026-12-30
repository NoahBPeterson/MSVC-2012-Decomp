// Simple list walks in mdmiscw.obj.
#include "bitvector.h"
#include "fleet/mdmiscw_s046.h"

// @ 0x101f78e0 exact
void WvmHideAddressOfHandleTypes(Tuple *t)
{
    for (; t; t = t->next)
        WvmCastArgumentToVoidPtr(*(Tuple **)((char *)t->field_24 + 0x18));
}

// @ 0x101f74b0 exact
tagBV *WvmGetDefLifetime(tagSYM *sym, unsigned bit)
{
    tagBV *bv = (tagBV *)*(void **)((char *)sym + 0x38);
    while (bv) {
        if (SbvTestBit((tagBV *)*(void **)((char *)bv + 4), bit))
            return (tagBV *)*(void **)((char *)bv + 4);
        bv = *(tagBV **)bv;
    }
    return 0;
}

// @ 0x101f8520 exact
void WvmRemoveLifetime(tagSYM *sym, tagBV *bv)
{
    tagBV *prev = 0, *cur = (tagBV *)*(void **)((char *)sym + 0x38);
    while (cur && *(tagBV **)((char *)cur + 4) != bv) {
        prev = cur;
        cur = *(tagBV **)cur;
    }
    SbvFree(bv);
    tagBV *next = *(tagBV **)cur;
    if (!prev)
        *(tagBV **)((char *)sym + 0x38) = next;
    else
        *(tagBV **)((char *)prev) = next;
}

// @ 0x101f7480 forced frame align pad
unsigned long WvmGetCorsigFromTupleList(tagCORSIGBUILDER *b, Tuple *list, unsigned char dir)
{
    unsigned n = 0;
    for (; list; list = list->next) {
        tagCORSIG *sig = WvmGetCorsigFromLeafTuple(list);
        IMetaEncodeCorsig(b, sig);
        ++n;
    }
    return n;
}

// @ 0x101f7240 forced frame align pad
tagCORSIG **WvmEncodeOmpParams(char *str, unsigned long n)
{
    if (!n)
        return 0;
    tagCORSIG **out = (tagCORSIG **)getmem(8, n << 2);
    for (unsigned i = 0; i < n; ++i)
        out[i] = WvmEncodeOmpArg((unsigned char)str[i]);
    return out;
}

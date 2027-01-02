// build: ltcg /Zc:wchar_t-
// imeta.obj: IMetaGetCallSiteInfo - the argument kinds, sizes and signatures of a call
// site (method def, member ref, method spec); every output may be null.
#include "metadata.h"

int IMetaIsMethodToken(tagCILMETASCOPE *, unsigned long);
int sub_1013d0b0(IMetaDataImport2 *import, unsigned type);     // whether the type is a value type
unsigned long CorSigCompressData(unsigned long value, void *out);
unsigned long CorSigCompressToken(unsigned token, void *out);
unsigned long IMetaGetSigInfo(tagCILMETASCOPE *, const unsigned char *sig, unsigned long size,
                              unsigned *type, unsigned *bytes, tagCORSIG **typeSig, unsigned *parameters,
                              int *convention, int *hasThis, int pool, int *extra);

int sub_101ee7c0(int);
int IMetaFindPinnedInSigModifier(const unsigned char *, unsigned long, const unsigned char **, unsigned long *);
unsigned long IMetaSkipSubSignature(const unsigned char *, unsigned long);

// @ 0x100ede90 forced 0,1,5,6,14,16,18,43,2,3,8,10,11,13~,7,9,12,15,17/42,4,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,38,39,40,41,37; reg _thisCount$1 ecx; reg _hasThis$1 eax
void __fastcall IMetaGetCallSiteInfo(tagCILMETASCOPE *scope, unsigned long token, unsigned *a3,
                                     unsigned *a4, unsigned *a5, int *argCount, int *thisCount,
                                     unsigned **const types, unsigned **const sizes, tagCORSIG ***const sigs,
                                     int pool, int *extra)
{
    tagCORSIG *ret;
    unsigned parent;
    const unsigned char *sig;
    unsigned long left;
    int nargs, hasThis;
    int i = 0;

    if (IMetaIsMethodToken(scope, token)) {
        unsigned type = token & 0xff000000;
        if (type == TK_MethodDef) {
            long hr = scope->import->GetMethodProps(token, &parent, 0, 0, 0, 0, &sig, &left, 0, 0);
            VERIFY_AT(0x10db, hr >= 0);
        } else if (type == TK_MemberRef) {
            long hr = scope->import->GetMemberRefProps(token, &parent, 0, 0, 0, &sig, &left);
            VERIFY_AT(0x10e1, hr >= 0);
        } else {
            if (g_103f9990.value)
                fatal(0x162);
            long hr = scope->import->GetMethodSpecProps(token, (unsigned *)&hasThis, &sig, &left);
            VERIFY_AT(0x10eb, hr >= 0);
            IMetaGetCallSiteInfo(scope, hasThis, a3, a4, a5, argCount, thisCount, types, sizes, sigs, pool, extra);
            return;
        }
    } else {
        long hr = scope->import->GetSigFromToken(token, &sig, &left);
        VERIFY_AT(0x10fb, hr >= 0);
    }
    unsigned long used = IMetaGetSigInfo(scope, sig, left, a4, a5, &ret, a3, &nargs, &hasThis, pool, extra);
    left -= used;
    if (argCount)
        *argCount = nargs;
    if (thisCount)
        *thisCount = hasThis;
    if (types && sizes) {
        int total = hasThis + nargs;
        if (total > 0) {
            *types = (unsigned *)getmem(pool, total * 4);
            *sizes = (unsigned *)getmem(pool, total * 4);
            if (sigs)
                *sigs = (tagCORSIG **)getmem(pool, total * 4);
            if (hasThis) {
                (*types)[0] = 0xc;
                (*sizes)[0] = 4;
                if (sigs) {
                    tagCORSIG *self = (tagCORSIG *)getmem(pool, 0xa);
                    unsigned long n;
                    if (sub_1013d0b0(scope->import, parent))
                        n = CorSigCompressData(0x11, self->data);      // ELEMENT_TYPE_VALUETYPE
                    else
                        n = CorSigCompressData(0x12, self->data);      // ELEMENT_TYPE_CLASS
                    self->length = CorSigCompressToken(parent, self->data + n) + n;
                    (*sigs)[0] = self;
                }
                i = 1;
            }
            while (i < nargs && left) {
                tagCORSIG *t;
                unsigned long u = IMetaGetTypeSig(sig + used, left, &t, pool);
                VERIFY_AT(0x112b, u <= left);
                used += u;
                left -= u;
                IMetaConvertCorElemType(scope, t->data, t->length, &(*types)[i], &(*sizes)[i], extra);
                if (sigs)
                    (*sigs)[i] = t;
                ++i;
            }
        }
        VERIFY_AT(0x1135, i == nargs && left == 0);
    }
}

// The bodies of sig_info_b18.cpp and type_signature.cpp: with them the link knows that the addresses of `ret` and `t`
// are not kept, and puts both into the homes of parameters that are not used any more.
__declspec(noinline) unsigned long __fastcall IMetaGetSigInfo(tagCILMETASCOPE *scope, const unsigned char *p,
    unsigned long remaining, unsigned *pElem1, unsigned *pElem2, tagCORSIG **ppSigOut,
    unsigned *pCallConv, int *pParamCount, int *pHasThis, int pool, int *pFlagsOut)
{
    unsigned long sig = 0;
    unsigned long typeParams = 0;
    unsigned long count;
    unsigned long total = CorSigUncompressData(p, &sig);
    VERIFY_AT(0xd28, total <= remaining);
    remaining -= total;
    if (pCallConv)
        *pCallConv = sub_101ee7c0(sig & 0xf);
    unsigned long hasThis = ((unsigned char)sig >> 5) & 1;
    if (pHasThis)
        *pHasThis = hasThis;
    if (sig & 0x10) {
        unsigned long n = CorSigUncompressData(p + total, &typeParams);
        VERIFY_AT(0xd37, n <= remaining);
        total += n;
        remaining -= n;
    }
    if (sig == 0xa) {
        unsigned long n = CorSigUncompressData(p + total, &count);
        VERIFY_AT(0xd40, n <= remaining);
        total += n;
        remaining -= n;
        while (count--) {
            n = IMetaSkipSigModifier(p + total, remaining);
            VERIFY_AT(0xd48, n <= remaining);
            total += n;
            remaining -= n;
            n = IMetaSkipSubSignature(p + total, remaining);
            VERIFY_AT(0xd4d, n <= remaining);
            total += n;
            remaining -= n;
        }
    }
    {
        unsigned long n = CorSigUncompressData(p + total, &count);
        VERIFY_AT(0xd55, n <= remaining);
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
        VERIFY_AT(0xd60, n <= remaining);
        total += n;
        tagCORSIG *type = retType;
        __assume(retType != 0);
        if (pElem1 && pElem2)
            IMetaConvertCorElemType(scope, type->data, type->length, pElem1, pElem2, pFlagsOut);
        if (ppSigOut)
            *ppSigOut = type;
    }
    return total;
}

__declspec(noinline) unsigned long IMetaGetTypeSig(const unsigned char *sig, unsigned long size, tagCORSIG **out, int pool)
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
        assert(IMETA_FILE, 0x9b0);
    memcpy(result->data + pinSize, type, result->length - pinSize);
    *out = result;
    return total;
}

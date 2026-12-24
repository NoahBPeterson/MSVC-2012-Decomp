// build: /GS /Zc:wchar_t-
// What the MSIL reader has to know about a method (imeta.obj).
#include "metadata.h"

struct EHClause { unsigned flags, tryOffset, tryLength, handlerOffset, handlerLength, token; };
struct COR_ILMETHOD_SECT_EH;
// The header of a method's code, unpacked.
struct COR_ILMETHOD_DECODER {
    unsigned char field_0 : 4, initLocals : 1;
    unsigned char field_1;
    unsigned short maxStack;
    unsigned codeSize;                          // 0x04
    unsigned localsToken;
    unsigned char *code;                        // 0x0c
    unsigned char field_10[8];
    COR_ILMETHOD_SECT_EH *exceptions;           // 0x18
    void *sections;
    unsigned EHCount() const;
};
// _DecoderInit@8 and _SectEH_EHClause@12: the whole-program link passes their arguments in registers.
extern "C" void __fastcall sub_101f20c0(COR_ILMETHOD_DECODER *decoder, const void *header);
extern "C" EHClause *__fastcall sub_101f2160(COR_ILMETHOD_SECT_EH *section, int index, EHClause *buffer);
void IMetaBuildEHMarkers(unsigned short clauseCount, void *clauses, unsigned *markerCount, void **markers, int);
void IMetaGetCallSiteInfo(tagCILMETASCOPE *, unsigned long token, unsigned *convention, unsigned *type, unsigned *bytes,
                          int *count, int *hasThis, unsigned **const types, unsigned **sizes, tagCORSIG ***const sigs,
                          int pool, int *);

// @ 0x101f0410 open 96% regalloc: whole body from the original; needs the whole-program link for the callees
void IMetaGetFuncData(tagCILMETASCOPE *scope, void *header, unsigned long token, unsigned **types, unsigned **sizes,
                      tagCORSIG ***sigs, unsigned **localTypes, unsigned **localSizes, tagCORSIG ***localSigs,
                      unsigned *localCount, unsigned char **code, unsigned *codeSize, int *initLocals,
                      unsigned *markerCount, void **markers, int arg)
{
    COR_ILMETHOD_DECODER decoder;
    sub_101f20c0(&decoder, header);
    *code = decoder.code;
    *codeSize = decoder.codeSize;
    *initLocals = decoder.initLocals;
    unsigned short clauseCount = decoder.EHCount();
    if (clauseCount) {
        EHClause *clauses = (EHClause *)getmem(8, clauseCount * sizeof(EHClause));
        for (int i = 0; i < clauseCount; i++) {
            EHClause buffer;
            clauses[i] = *sub_101f2160(decoder.exceptions, i, &buffer);
        }
        IMetaBuildEHMarkers(clauseCount, clauses, markerCount, markers, arg);
    } else {
        *markerCount = 0;
        *markers = 0;
    }

    const unsigned char *sig;
    unsigned long sigSize;
    VERIFY_AT(0x1063, scope->import->GetMethodProps(token, 0, 0, 0, 0, 0, &sig, &sigSize, 0, 0) >= 0);
    unsigned long convention;
    unsigned long at = CorSigUncompressData(sig, &convention);
    VERIFY_AT(0x1067, at <= sigSize);
    sigSize -= at;
    if (convention & 0x10) {                    // generic
        unsigned long typeParameters;
        at += CorSigUncompressData(sig + at, &typeParameters);
    }
    unsigned long data;
    unsigned long n = CorSigUncompressData(sig + at, &data);
    VERIFY_AT(0x1075, n <= sigSize);
    int parameters = data;
    if (convention & 0x20)                      // has a `this`
        parameters++;
    if (parameters > 0) {
        IMetaGetCallSiteInfo(scope, token, 0, 0, 0, 0, 0, types, sizes, sigs, 8, 0);
    } else {
        *types = 0;
        *sizes = 0;
        *sigs = 0;
    }

    if (!decoder.localsToken) {
        *localCount = 0;
        *localTypes = 0;
        *localSizes = 0;
        *localSigs = 0;
        return;
    }
    VERIFY_AT(0x108d, scope->import->GetSigFromToken(decoder.localsToken, &sig, &sigSize) >= 0);
    at = CorSigUncompressData(sig, &convention);
    VERIFY_AT(0x1093, at <= sigSize);
    sigSize -= at;
    n = CorSigUncompressData(sig + at, (unsigned long *)localCount);
    int count = *localCount;
    VERIFY_AT(0x109c, n <= sigSize);
    sigSize -= n;
    at += n;
    if (count > 0) {
        unsigned *newTypes = (unsigned *)getmem(8, count * sizeof(unsigned));
        unsigned *newSizes = (unsigned *)getmem(8, count * sizeof(unsigned));
        tagCORSIG **newSigs = (tagCORSIG **)getmem(8, count * sizeof(tagCORSIG *));
        int i;
        for (i = 0; i < count && sigSize; i++) {
            tagCORSIG *typeSig;
            n = IMetaGetTypeSig(sig + at, sigSize, &typeSig, 8);
            VERIFY_AT(0x10ad, n <= sigSize);
            sigSize -= n;
            at += n;
            IMetaConvertCorElemType(scope, typeSig->data, typeSig->size, &newTypes[i], &newSizes[i], 0);
            if (newSigs)
                newSigs[i] = typeSig;
        }
        VERIFY_AT(0x10b6, i == count && !sigSize);
        *localTypes = newTypes;
        *localSizes = newSizes;
        *localSigs = newSigs;
    } else {
        *localTypes = 0;
        *localSizes = 0;
        *localSigs = 0;
    }
}

// build: /GS /Zc:wchar_t-
// What a method token says about its method (imeta.obj).
#include "metadata.h"

char *IMetaGetName(tagCILMETASCOPE *, unsigned long token, char **className);
char IMetaGetMethodType(tagCILMETASCOPE *, unsigned long token);
unsigned long IMetaGetSigInfo(tagCILMETASCOPE *, const unsigned char *sig, unsigned long size, unsigned *type,
                              unsigned *bytes, tagCORSIG **typeSig, unsigned *, int *, int *, int, int *);
void *MSILRvaToVa(tagCILMETASCOPE *, unsigned long rva);
void MSILAddRVA(unsigned long rva, int);
void MSILCreateSsrExtEntry(char *className, char *name, unsigned, unsigned type, unsigned bytes, tagCORSIG *typeSig, int,
                           unsigned long token, void *code, int, char methodType, const unsigned char *sig,
                           unsigned long sigSize);
void MSILByteCodesPrePass(tagCILMETASCOPE *, unsigned char *code, unsigned size);

// The header of a method's code, unpacked.
struct COR_ILMETHOD_DECODER {
    unsigned short flags;
    unsigned short maxStack;
    unsigned codeSize;                          // 0x04
    unsigned localsToken;
    unsigned char *code;                        // 0x0c
    unsigned char field_10[8];
    void *exceptions, *sections;                // 0x18
};
// _DecoderInit@8: the whole-program link passes its arguments in registers.
void __fastcall sub_101f20c0(COR_ILMETHOD_DECODER *decoder, const unsigned char *code);

// @ 0x101f08c0 forced 0,1,2,3,4,5,6,13,7,8,9,10,11,12; frame align on
char *IMetaGetMethodInfo(tagCILMETASCOPE *scope, unsigned long token, unsigned *type, unsigned *bytes,
                         tagCORSIG **typeSig, unsigned *parameters, char **className, int kind)
{
    unsigned method;
    const unsigned char *sig;
    unsigned long sigSize;
    if (TokenKindOf(token) == TK_MemberRef) {
        VERIFY_AT(0x13f1, scope->import->GetMemberRefProps(token, &method, 0, 0, 0, &sig, &sigSize) >= 0);
    } else if (TokenKindOf(token) == TK_MethodDef) {
        VERIFY_AT(0x13f7, scope->import->GetMethodProps(token, &method, 0, 0, 0, 0, &sig, &sigSize, 0, 0) >= 0);
    } else {
        if (g_103f9990.value)
            fatal(354);
        VERIFY_AT(0x13ff, scope->import->GetMethodSpecProps(token, &method, &sig, &sigSize) >= 0);
        return IMetaGetMethodInfo(scope, method, type, bytes, typeSig, parameters, className, kind);
    }
    char *name = IMetaGetName(scope, token, className);
    IMetaGetSigInfo(scope, sig, sigSize, type, bytes, typeSig, parameters, 0, 0, kind, 0);
    return name;
}

// @ 0x101f0000 forced frame align pad
void IMetaGetDefdFuncSyms(tagCILMETASCOPE *scope, unsigned long method, int)
{
    const unsigned char *sig;
    unsigned long sigSize;
    unsigned long rva;
    unsigned long implFlags;
    VERIFY_AT(0xf90, scope->import->GetMethodProps(method, 0, 0, 0, 0, 0, &sig, &sigSize, &rva, &implFlags) >= 0);
    if (!(implFlags & 3) && rva) {              // the body is IL
        char *className;
        char *name = IMetaGetName(scope, method, &className);
        unsigned type, bytes, parameters;
        tagCORSIG *typeSig;
        int convention, hasThis;
        IMetaGetSigInfo(scope, sig, sigSize, &type, &bytes, &typeSig, &parameters, &convention, &hasThis, 4, 0);
        void *header = MSILRvaToVa(scope, rva);
        MSILAddRVA(rva, 0);
        char methodType = IMetaGetMethodType(scope, method);
        MSILCreateSsrExtEntry(className, name, parameters, type, bytes, typeSig, convention, method, header, hasThis,
                              methodType, sig, sigSize);
        COR_ILMETHOD_DECODER decoder;
        sub_101f20c0(&decoder, (const unsigned char *)header);
        MSILByteCodesPrePass(scope, decoder.code, decoder.codeSize);
    }
}

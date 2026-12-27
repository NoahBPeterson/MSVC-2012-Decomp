// build: /GS /Zc:wchar_t-
// The token in one metadata scope for what a token of another scope stands for (imeta.obj).
#include "metadata.h"

extern "C" const _GUID IID_IMetaDataAssemblyImport, IID_IMetaDataAssemblyEmit;
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" void *__cdecl _alloca(unsigned);
#pragma intrinsic(memset, _alloca)

unsigned long IMetaCopyMethodSig(tagCILMETASCOPE *from, tagCILMETASCOPE *to, const unsigned char *sig,
                                 const unsigned char **out, unsigned long size, unsigned long *used);

// @ 0x101f0ec0 forced 0,1,68,2,3,4,5,6,7,8,33,34,35,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67; frame align pad
unsigned IMetaGetTokenFromScope(tagCILMETASCOPE *from, tagCILMETASCOPE *to, unsigned token)
{
    unsigned short name[0x1020];
    unsigned parent, newParent, result;
    const unsigned char *sig;
    unsigned long sigSize, newSigSize, typeFlags;
    const void *key, *hash;
    unsigned long keySize, hashSize, flags;

    if (TokenIsNil(token))
        return 0;
    switch (TokenKindOf(token)) {
    case 0:
        VERIFY_AT(0x9cd, from->import->GetModuleRefProps(token, name, 0x1020, 0) >= 0);
        VERIFY_AT(0x9d0, to->emit->DefineModuleRef(name, &result) >= 0);
        break;
    case TK_TypeRef:
    case TK_TypeDef:
        if (TokenKindOf(token) == TK_TypeDef) {
            VERIFY_AT(0x9d9, from->import->GetTypeDefProps(token, name, 0x1020, 0, &typeFlags, 0) >= 0);
            if ((typeFlags & 7) >= 2) {             // a nested type
                VERIFY_AT(0x9de, from->import->GetNestedClassProps(token, &parent) >= 0);
            } else {
                parent = 0;
            }
        } else {
            VERIFY_AT(0x9e9, from->import->GetTypeRefProps(token, &parent, name, 0x1020, 0) >= 0);
        }
        newParent = from != to ? IMetaGetTokenFromScope(from, to, parent) : parent;
        if (newParent && TokenKindOf(newParent) == TK_TypeDef) {
            unsigned scope = IMetaGetTokenFromScope(to, to, newParent);
            VERIFY_AT(0xa02, to->emit->DefineTypeRefByName(scope, name, &newParent) >= 0);
        }
        VERIFY_AT(0xa06, to->emit->DefineTypeRefByName(newParent, name, &result) >= 0);
        break;
    case TK_AssemblyRef: {
        ASSEMBLYMETADATA data;
        if (!from->assemblyImport)
            VERIFY_AT(0xa15, from->import->QueryInterface(IID_IMetaDataAssemblyImport,
                                                          (void **)&from->assemblyImport) >= 0);
        memset(&data, 0, sizeof data);
        VERIFY_AT(0xa23, from->assemblyImport->GetAssemblyRefProps(token, 0, 0, 0, 0, 0, &data, 0, 0, 0) >= 0);
        data.locale = data.localeSize ? (unsigned short *)_alloca(data.localeSize * sizeof(unsigned short)) : 0;
        VERIFY_AT(0xa30, from->assemblyImport->GetAssemblyRefProps(token, &key, &keySize, name, 0x1020, 0, &data,
                                                                   &hash, &hashSize, &flags) >= 0);
        if (!to->assemblyEmit)
            VERIFY_AT(0xa35, to->emit->QueryInterface(IID_IMetaDataAssemblyEmit, (void **)&to->assemblyEmit) >= 0);
        VERIFY_AT(0xa3e, to->assemblyEmit->DefineAssemblyRef(key, keySize, name, &data, hash, hashSize, flags,
                                                             &result) >= 0);
        break;
    }
    case TK_FieldDef:
    case TK_MethodDef: {
        const unsigned char *newSig;
        VERIFY_AT(0xa4a, from->import->GetMemberProps(token, &parent, name, 0x1020, 0, 0, &sig, &sigSize, 0, 0, 0, 0,
                                                      0) >= 0);
        newParent = IMetaGetTokenFromScope(from, to, parent);
        IMetaCopyMethodSig(from, to, sig, &newSig, sigSize, &newSigSize);
        VERIFY_AT(0xa53, to->emit->DefineMemberRef(newParent, name, newSig, newSigSize, &result) >= 0);
        break;
    }
    case TK_MemberRef: {
        const unsigned char *newSig;
        VERIFY_AT(0xa59, from->import->GetMemberRefProps(token, &parent, name, 0x1020, 0, &sig, &sigSize) >= 0);
        newParent = IMetaGetTokenFromScope(from, to, parent);
        IMetaCopyMethodSig(from, to, sig, &newSig, sigSize, &newSigSize);
        VERIFY_AT(0xa62, to->emit->DefineMemberRef(newParent, name, newSig, newSigSize, &result) >= 0);
        break;
    }
    case TK_MethodSpec: {
        const unsigned char *newSig;
        if (g_103f9990.value)
            fatal(354);
        VERIFY_AT(0xa6b, from->import->GetMethodSpecProps(token, &parent, &sig, &sigSize) >= 0);
        newParent = IMetaGetTokenFromScope(from, to, parent);
        IMetaCopyMethodSig(from, to, sig, &newSig, sigSize, &newSigSize);
        VERIFY_AT(0xa74, to->emit->DefineMethodSpec(newParent, newSig, newSigSize, &result) >= 0);
        break;
    }
    default:
        VERIFY_AT(0xa8c, false);
    }
    return result;
}

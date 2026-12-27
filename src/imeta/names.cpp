// build: /GS /Zc:wchar_t-
// Names of the members and types of a metadata scope (imeta.obj).
#include "metadata.h"
#include "context.h"

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned page, unsigned long flags,
                                                                   const unsigned short *text, int length, char *out,
                                                                   int max, const char *, int *);
void MSILCreateNameFromSig(char *const out, unsigned long max, const unsigned char *sig, unsigned long size);

// @ 0x101f02b0 exact
int IMetaGetFullClassName(tagCILMETASCOPE *scope, unsigned type, char *out, int max)
{
    unsigned short name[1000];
    int at = 0;
    unsigned outer;
    long hr;
    if (TokenKindOf(type) != TK_TypeRef) {
        hr = scope->import->GetNestedClassProps(type, &outer);
    } else {
        hr = scope->import->GetTypeRefProps(type, &outer, 0, 0, 0);
        if (hr < 0 || (TokenKindOf(outer) != TK_TypeRef && TokenKindOf(outer) != TK_TypeDef))
            hr = 0x80004005;
    }
    if (hr >= 0) {
        at = IMetaGetFullClassName(scope, outer, out, max);
        out[at++] = '.';
    }
    if (TokenKindOf(type) == TK_TypeDef) {
        VERIFY_AT(0x1455, scope->import->GetTypeDefProps(type, name, 1000, 0, 0, 0) >= 0);
    } else {
        VERIFY_AT(0x145c, scope->import->GetTypeRefProps(type, 0, name, 1000, 0) >= 0);
    }
    return WideCharToMultiByte(65001, 0, name, -1, out + at, max - at, 0, 0) + at - 1;
}

// @ 0x101f0b60 forced 0,1,2,3,4,5,6,33,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32; frame align on
char *IMetaGetName(tagCILMETASCOPE *scope, unsigned long token, char **className)
{
    unsigned type = 0;
    *className = 0;
    switch (TokenKindOf(token)) {
    case TK_TypeRef:
    case TK_TypeDef:
        break;
    case TK_MemberRef:
        VERIFY_AT(0x1478, scope->import->GetMemberRefProps(token, &type, 0, 0, 0, 0, 0) >= 0);
        if (TokenKindOf(type) == TK_FieldDef || TokenKindOf(type) == TK_MethodDef)
            return IMetaGetName(scope, type, className);
        break;
    case TK_FieldDef:
        VERIFY_AT(0x1483, scope->import->GetFieldProps(token, &type, 0, 0, 0, 0, 0, 0, 0, 0, 0) >= 0);
        break;
    case TK_MethodDef:
        VERIFY_AT(0x1489, scope->import->GetMethodProps(token, &type, 0, 0, 0, 0, 0, 0, 0, 0) >= 0);
        break;
    case TK_MethodSpec:
        if (g_103f9990.value)
            fatal(354);
        VERIFY_AT(0x1491, scope->import->GetMethodSpecProps(token, &type, 0, 0) >= 0);
        return IMetaGetName(scope, type, className);
    default:
        return 0;
    }
    const char *name;
    VERIFY_AT(0x149c, scope->import->GetNameFromToken(token, &name) >= 0);
    if (!TokenIsNil(type)) {
        if (TokenKindOf(type) == TK_TypeSpec) {
            const unsigned char *sig;
            unsigned long size;
            VERIFY_AT(0x14aa, scope->import->GetTypeSpecFromToken(type, &sig, &size) >= 0);
            MSILCreateNameFromSig(tlsContext.managedName, 0x101e, sig, size);
        } else {
            IMetaGetFullClassName(scope, type, tlsContext.managedName, sizeof(tlsContext.managedName));
        }
        *className = tlsContext.managedName;
    } else {
        *className = 0;
    }
    return (char *)name;
}

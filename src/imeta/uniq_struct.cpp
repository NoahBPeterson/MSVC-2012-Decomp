// build: ltcg /GS /Zc:wchar_t-
// IMetaAddCustomAttribute and IMetaCreateUniqStruct (imeta.obj). Two callees stand here with their bodies, because the
// calls leave out the arguments that they do not read.
#include "metadata.h"

extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
unsigned IMetaGetMSCorLibScope(tagCILMETASCOPE *);
unsigned long IMetaClassToken(tagCILMETASCOPE *, const unsigned short *name);
unsigned long IMetaGetCustomAttributeData(char *out, char *text);
unsigned long IMetaAddNewMemberRef(tagCILMETASCOPE *, char *name, unsigned long, unsigned long, tagCORSIG *, tagCORSIG *,
                                   tagCORSIG **, unsigned *, unsigned char, unsigned char, unsigned parent);
unsigned long CorSigCompressToken(unsigned token, void *out);

// As in imeta.cpp.
__declspec(noinline) unsigned IMetaGetTypeRefToken(tagCILMETASCOPE *scope, unsigned *token, const unsigned short *name, int)
{
    if (*token == 0) {
        unsigned from = IMetaGetMSCorLibScope(scope);
        if (((long (__stdcall *)(IMetaDataImport2 *, unsigned, const unsigned short *, unsigned *))
             (*(void ***)scope->import)[55])(scope->import, from, name, token) < 0)
            VERIFY_AT(0x1219, scope->emit->DefineTypeRefByName(from, name, token) >= 0);
    }
    return *token;
}

// As in imeta.cpp.
__declspec(noinline) unsigned long IMetaMakeClassSigTok(unsigned char *out, int, int token)
{
    unsigned long size = CorSigCompressToken(token, out);
    if ((int)size < 0) {
        *(unsigned long *)out = token & 0xffffff;
        size = 4;
    }
    return size;
}

// @ 0x101ee320 forced frame align pad
unsigned long IMetaAddCustomAttribute(tagCILMETASCOPE *scope, unsigned owner, unsigned *constructor, char *text,
                                      const unsigned short *type, int)
{
    if (*constructor == 0) {
        unsigned ref = 0;
        tagCORSIG *returnSig = (tagCORSIG *)getmem(8, 5);
        returnSig->data[0] = 1;                 // void
        returnSig->length = 1;
        IMetaGetTypeRefToken(scope, &ref, type, 0);
        if (scope->import->FindMemberRef(ref, L".ctor", 0, 0, constructor) < 0)
            *constructor = IMetaAddNewMemberRef(scope, ".ctor", 0, 0, 0, returnSig, 0, 0, 1, 0, ref);
    }
    unsigned length = 0;
    if (text)
        length = strlen(text);
    char *data = getmem(8, length + 8);
    unsigned long size = IMetaGetCustomAttributeData(data, text);
    unsigned attribute;
    VERIFY_AT(0x1326, scope->emit->DefineCustomAttribute(owner, *constructor, data, size, &attribute) >= 0);
    return attribute;
}

// @ 0x101ef0a0 exact
void IMetaCreateUniqStruct(tagCILMETASCOPE *scope, tagCORSIG *sig, int, unsigned size)
{
    unsigned rest = size;
    unsigned short name[] = L"$VCls$0000000000";
    VERIFY_AT(0x345, !FWvmSafe.value);
    unsigned short *digit = &name[14];
    do {
        *digit-- += rest % 10;
        rest /= 10;
    } while (rest);
    unsigned type;
    unsigned token;
    if (scope->import->FindTypeDefByName(name, 0, &type) != 0) {
        token = IMetaClassToken(scope, L"System.ValueType");
        VERIFY_AT(0x351, !TokenIsNil(token));
        VERIFY_AT(0x359, scope->emit->DefineTypeDef(name, 0x108, token, 0, &type) >= 0);
        VERIFY_AT(0x35d, scope->emit->SetClassLayout(type, 0, 0, size) >= 0);
    }
    VERIFY_AT(0x364, scope->emit->DefineImportType(0, 0, 0, scope->import, type, 0, &token) >= 0);
    sig->data[0] = ELEMENT_TYPE_VALUETYPE;
    sig->length = IMetaMakeClassSigTok(sig->data + 1, 0, token) + 1;
}

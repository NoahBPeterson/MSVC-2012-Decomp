// build: ltcg /Ob1 /Zc:wchar_t-
// @ 0x1013d1c0 forced 0,1,2,3,4,15,16,17,5,6,7,8,13,14~/9,10,12,11; frame align pad; conv ?IMetaGetStrongAssemblyName@@YIPAGPAUtagCILMETASCOPE@@IH@Z dead=2
// IMetaResolveTypeRefImport from imeta.obj (also in the 2005 compiler, imeta.c 10b62a00):
// resolve a TypeRef token to its scope and typedef.
#include <utility>

struct tagCILMETASCOPE {
    char field_0[0x18];
    void *import;                       // 0x18
};

struct tagASSEMBLYLIST {
    int field_0[3];
    unsigned token;                     // 0x0c
    tagCILMETASCOPE scope;              // 0x10
    char field_2c[0x1c];
    tagASSEMBLYLIST *next;               // 0x48
};
class NoValidation;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagASSEMBLYLIST *, NoValidation> AssemblyList;

struct MetaImportVtbl {
    void *field_0[14];
    int (__stdcall *GetTypeRefProps)(void *, unsigned, unsigned *, unsigned short *, unsigned, unsigned *);
    void *field_3c[27];
    int (__stdcall *GetModuleRefProps)(void *, unsigned, unsigned short *, unsigned, unsigned *);  // 0xa8
};

char *getmem(unsigned pool, unsigned size);
unsigned IMetaFindTypeDefByName(tagCILMETASCOPE *, const unsigned short *, unsigned, int *);
tagCILMETASCOPE *IMetaFindAssemblyByToken(unsigned);
tagCILMETASCOPE *IMetaFindAssemblyByName(const unsigned short *, unsigned);
tagCILMETASCOPE *IMetaFindAssemblyByWeakName(unsigned short *, unsigned);
unsigned short *IMetaGetStrongAssemblyName(tagCILMETASCOPE *, unsigned, int);
unsigned short *IMetaGetModuleRefName(tagCILMETASCOPE *, unsigned, int);
int __fastcall IMetaResolveTypeRefImport(tagCILMETASCOPE *, unsigned, unsigned short **,
    tagCILMETASCOPE **, unsigned short **, int *, unsigned *);

int __fastcall IMetaResolveTypeRefImport(tagCILMETASCOPE *scope, unsigned token, unsigned short **pName,
    tagCILMETASCOPE **pScope, unsigned short **pOwner, int *pIdx, unsigned *pTd)
{
    unsigned short *name;
    unsigned resScope;
    unsigned cch;
    tagCILMETASCOPE *found;
    int ret = 0;
    void *imp = scope->import;

    (*(MetaImportVtbl **)imp)->GetTypeRefProps(imp, token, &resScope, 0, 0, &cch);
    cch++;
    name = (unsigned short *)getmem(4, cch * 2);
    *pName = name;
    (*(MetaImportVtbl **)imp)->GetTypeRefProps(imp, token, 0, name, cch, 0);
    *pOwner = 0;
    *pScope = 0;
    switch (resScope & 0xff000000) {
    case 0:                                 // this module
    case 0x20000000:                        // this assembly
        *pScope = scope;
        break;
    case 0x1a000000:                        // ModuleRef
        found = IMetaFindAssemblyByToken(resScope);
        *pScope = found;
        if (found == 0) {
            *pOwner = IMetaGetModuleRefName(scope, resScope, 0);
            *pScope = IMetaFindAssemblyByName(*pOwner, resScope);
        }
        break;
    case 0x01000000:                        // nested TypeRef
        IMetaResolveTypeRefImport(scope, resScope, pName, pScope, pOwner, pIdx, &resScope);
        break;
    default:                                // AssemblyRef
        found = IMetaFindAssemblyByToken(resScope);
        *pScope = found;
        if (found == 0) {
            *pOwner = IMetaGetStrongAssemblyName(scope, resScope, 0);
            *pScope = IMetaFindAssemblyByName(*pOwner, resScope);
            if (*pScope == 0) {
                *pScope = IMetaFindAssemblyByWeakName(*pOwner, resScope);
                if (*pScope == 0) {
                    *pScope = scope;
                    *pTd = IMetaFindTypeDefByName(scope, name, resScope, pIdx);
                    return (*pTd != 0);
                }
            }
        }
        break;
    }
    if (*pScope != 0) {
        *pTd = IMetaFindTypeDefByName(*pScope, name, resScope, pIdx);
        ret = 1;
    }
    return (ret);
}

// The link looks into these two: the first leaves ecx alone and does not touch the caller's token, the second does not
// read its last argument.
__declspec(noinline) tagCILMETASCOPE *IMetaFindAssemblyByToken(unsigned token)
{
    for (tagASSEMBLYLIST *record = AssemblyList.value; record != 0; record = record->next) {
        if (record->token == token)
            return &record->scope;
    }
    return 0;
}

__declspec(noinline) unsigned short *IMetaGetModuleRefName(tagCILMETASCOPE *scope, unsigned token, int)
{
    unsigned length;
    void *import = scope->import;
    (*(MetaImportVtbl **)import)->GetModuleRefProps(import, token, 0, 0, &length);
    unsigned short *name = (unsigned short *)getmem(0x20, length * 2);
    import = scope->import;
    (*(MetaImportVtbl **)import)->GetModuleRefProps(import, token, name, length, &length);
    return name;
}

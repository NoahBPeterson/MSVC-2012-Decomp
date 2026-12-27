// build: /Zc:wchar_t-
// Gives a library helper's symbol its metadata member reference and custom attribute.
enum OMPHELPER_ENUM { OMPH_MIN = 0 };
struct tagCORSIG;
struct tagCILMETASCOPE;
struct tagOMPHELPER {
    char *name;
    char *metadataName;
    unsigned char bracket;
    unsigned char hasMetadata;
    char field_a[2];
    unsigned long paramCount;
    unsigned char returnKind;
    char field_11[3];
    char *params;
};
extern const tagOMPHELPER OmpHelperArray[];

#pragma pack(push, 1)
struct HelperInfo { char field_0[0x10]; unsigned long token; unsigned char kind; };
struct tagSYMBOL {
    char field_0[0x20];
    unsigned long flags;
    char field_24[0x29];
    unsigned long token;
    char field_51[3];
    HelperInfo *info;
};
#pragma pack(pop)
struct tagMOD { char field_0[0x2f4]; char scope[0x3c]; unsigned memberRefs; unsigned attributes; };
struct TLSBLOCK { char field_0[0x850]; tagMOD *mod; };
extern __declspec(thread) TLSBLOCK tls_0;
tagCORSIG *__fastcall WvmEncodeOmpArg(unsigned char);
tagCORSIG **__fastcall WvmEncodeOmpParams(char *, unsigned long);
unsigned long __fastcall IMetaAddNewMemberRef(tagCILMETASCOPE *, char *, unsigned long, unsigned long, tagCORSIG *, tagCORSIG *, tagCORSIG **, unsigned *, unsigned char, unsigned char, unsigned);
unsigned long __fastcall IMetaAddCustomAttribute(tagCILMETASCOPE *, unsigned, unsigned *, char *, const unsigned short *, int);
// @ 0x101d9720 forced conv ?IMetaAddCustomAttribute@@YIKPAUtagCILMETASCOPE@@IPAIPADPBGH@Z dead=5
void __fastcall OmpGetLibHelperMetadata(tagSYMBOL *sym, OMPHELPER_ENUM helper, unsigned long flags, tagCORSIG *sig)
{
    tagCORSIG *result = WvmEncodeOmpArg(OmpHelperArray[helper].returnKind);
    tagCORSIG **params = WvmEncodeOmpParams(OmpHelperArray[helper].params, OmpHelperArray[helper].paramCount);
    tagCORSIG *passed = OmpHelperArray[helper].hasMetadata ? sig : 0;
    unsigned long token = IMetaAddNewMemberRef((tagCILMETASCOPE *)tls_0.mod->scope, OmpHelperArray[helper].name,
                                               OmpHelperArray[helper].paramCount, flags,
                                               passed, result, params,
                                               &tls_0.mod->memberRefs, 0, 1, 0);
    IMetaAddCustomAttribute((tagCILMETASCOPE *)tls_0.mod->scope, token, &tls_0.mod->attributes,
                            OmpHelperArray[helper].metadataName, L"System.Runtime.CompilerServices.DecoratedNameAttribute", 0);
    if (OmpHelperArray[helper].hasMetadata)
        sym->token = token;
    else {
        sym->info->token = token;
        sym->info->kind = 6;
    }
    sym->flags |= 0x1200000;
}

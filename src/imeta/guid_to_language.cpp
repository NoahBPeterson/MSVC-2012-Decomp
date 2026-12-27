// IMetaMapGuidToLanguage (imeta.obj): the CodeView number of a source language, from the GUID in a symbol file.
#pragma pack(push, 1)
struct _GUID { unsigned long data1; unsigned short data2, data3; unsigned char data4[8]; };
#pragma pack(pop)
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
extern "C" const _GUID CorSym_LanguageType_C;
extern "C" const _GUID CorSym_LanguageType_CPlusPlus;
extern "C" const _GUID CorSym_LanguageType_CSharp;
extern "C" const _GUID CorSym_LanguageType_Basic;
extern "C" const _GUID CorSym_LanguageType_Java;
extern "C" const _GUID CorSym_LanguageType_Cobol;
extern "C" const _GUID CorSym_LanguageType_Pascal;
extern "C" const _GUID CorSym_LanguageType_ILAssembly;
extern "C" const _GUID CorSym_LanguageType_JScript;
extern "C" const _GUID CorSym_LanguageType_MCPlusPlus;

// @ 0x101f1890 exact
int IMetaMapGuidToLanguage(_GUID *guid)
{
    if (memcmp(guid, &CorSym_LanguageType_C, sizeof(_GUID)) == 0)
        return 0;
    if (memcmp(guid, &CorSym_LanguageType_CPlusPlus, sizeof(_GUID)) == 0)
        return 1;
    if (memcmp(guid, &CorSym_LanguageType_CSharp, sizeof(_GUID)) == 0)
        return 10;
    if (memcmp(guid, &CorSym_LanguageType_Basic, sizeof(_GUID)) == 0)
        return 11;
    if (memcmp(guid, &CorSym_LanguageType_Java, sizeof(_GUID)) == 0)
        return 13;
    if (memcmp(guid, &CorSym_LanguageType_Cobol, sizeof(_GUID)) == 0)
        return 6;
    if (memcmp(guid, &CorSym_LanguageType_Pascal, sizeof(_GUID)) == 0)
        return 4;
    if (memcmp(guid, &CorSym_LanguageType_ILAssembly, sizeof(_GUID)) == 0)
        return 12;
    if (memcmp(guid, &CorSym_LanguageType_JScript, sizeof(_GUID)) == 0)
        return 14;
    if (memcmp(guid, &CorSym_LanguageType_MCPlusPlus, sizeof(_GUID)) == 0)
        return 1;
    return 15;
}

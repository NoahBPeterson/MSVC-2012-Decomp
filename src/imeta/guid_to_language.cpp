// IMetaMapGuidToLanguage (imeta.obj): the CodeView number of a source language, from the GUID in a symbol file.
#pragma pack(push, 1)
struct _GUID { unsigned long data1; unsigned short data2, data3; unsigned char data4[8]; };
#pragma pack(pop)
extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
extern const _GUID g_1003ab54;
extern const _GUID g_1003ab44;
extern const _GUID g_1003ab34;
extern const _GUID g_1003ab24;
extern const _GUID g_1003ab14;
extern const _GUID g_1003ab04;
extern const _GUID g_1003aaf4;
extern const _GUID g_1003aae4;
extern const _GUID g_1003aad4;
extern const _GUID g_1003aac4;

// @ 0x101f1890 exact
int IMetaMapGuidToLanguage(_GUID *guid)
{
    if (memcmp(guid, &g_1003ab54, sizeof(_GUID)) == 0)
        return 0;
    if (memcmp(guid, &g_1003ab44, sizeof(_GUID)) == 0)
        return 1;
    if (memcmp(guid, &g_1003ab34, sizeof(_GUID)) == 0)
        return 10;
    if (memcmp(guid, &g_1003ab24, sizeof(_GUID)) == 0)
        return 11;
    if (memcmp(guid, &g_1003ab14, sizeof(_GUID)) == 0)
        return 13;
    if (memcmp(guid, &g_1003ab04, sizeof(_GUID)) == 0)
        return 6;
    if (memcmp(guid, &g_1003aaf4, sizeof(_GUID)) == 0)
        return 4;
    if (memcmp(guid, &g_1003aae4, sizeof(_GUID)) == 0)
        return 12;
    if (memcmp(guid, &g_1003aad4, sizeof(_GUID)) == 0)
        return 14;
    if (memcmp(guid, &g_1003aac4, sizeof(_GUID)) == 0)
        return 1;
    return 15;
}

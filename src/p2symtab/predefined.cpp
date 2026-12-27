// What the compiler knows about some functions by their names (SsrTryAddEntryPredefinedInfo).
#pragma pack(push, 1)
struct PredefInfo {
    const char *name;
    unsigned prefix;            // 1: every name that starts with it
    unsigned flags;             // for tagSYMBOL::field_20
    unsigned char flags2;       // for tagSYMBOL::field_3f
    unsigned caseSensitive;
    unsigned last;              // no other entry is looked at
};
#pragma pack(pop)
extern const PredefInfo g_10001968[9];

// @ 0x10001968 data
const PredefInfo g_10001968[9] = {
    { "??0Object@System@@$$FQE$AAM@XZ", 0, 0xc000000, 0x04, 1, 1 },
    { "??0", 1, 0x0, 0x01, 0, 0 },
    { "??$?0", 1, 0x0, 0x01, 0, 0 },
    { "??1", 1, 0x0, 0x02, 0, 0 },
    { "??$?1", 1, 0x0, 0x02, 0, 0 },
    { "__penter", 0, 0x0, 0x08, 1, 1 },
    { "__pexit", 0, 0x0, 0x08, 1, 1 },
    { "_CAP_Enter_Function", 0, 0x0, 0x08, 1, 1 },
    { "_CAP_Exit_Function", 0, 0x0, 0x08, 1, 1 },
};

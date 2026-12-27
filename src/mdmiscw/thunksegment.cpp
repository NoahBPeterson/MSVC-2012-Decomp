#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    int field_8;
    tagSYMBOL *section;
    char field_10[0x3c];
    unsigned char kind;
    char field_4d[5];
    unsigned long attributes;
};
#pragma pack(pop)
int SsrMapSectionAttributes(tagSYMBOL *section, char **name, unsigned long *attributes);

// Moves a native-to-managed thunk into the section for code without execute protection.
// @ 0x1014d1c0 exact
void WvmChangeNativeToManagedThunkSegment(tagSYMBOL *thunk)
{
    unsigned long attributes;
    tagSYMBOL *section = thunk->section;
    section->kind = 0x1f;
    section->name = ".nep";
    SsrMapSectionAttributes(section, 0, &attributes);
    section->attributes = attributes;
}

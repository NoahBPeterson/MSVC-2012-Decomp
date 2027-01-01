#include "fesymbol.h"
#pragma pack(push, 1)
#pragma pack(pop)
int SsrMapSectionAttributes(tagSYMBOL *section, char **name, unsigned long *attributes);

// Moves a native-to-managed thunk into the section for code without execute protection.
// @ 0x1014d1c0 exact
void WvmChangeNativeToManagedThunkSegment(tagSYMBOL *thunk)
{
    unsigned long attributes;
    tagSYMBOL *section = thunk->section_c;
    section->kind_4c = 0x1f;
    section->name = ".nep";
    SsrMapSectionAttributes(section, 0, &attributes);
    section->attributes_52 = attributes;
}

#include "fesymbol.h"
#pragma pack(push, 1)
#pragma pack(pop)
void coff_closesection(tagSYMBOL *section);

// Closes a section and clears what was written of it, so it can be filled again.
// @ 0x101aef90 exact
void CoffRecreateSection(tagSYMBOL *section)
{
    coff_closesection(section);
    section->field_67 = 0;
    section->offset = 0;
    section->field_4e = 0;
}

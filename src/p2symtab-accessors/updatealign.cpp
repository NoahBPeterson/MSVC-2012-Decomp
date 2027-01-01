#include "fesymbol.h"
#pragma pack(push, 1)
#pragma pack(pop)

// Raises the alignment of a section. The first call sets it.
// @ 0x1011cbb0 forced 0,5,7,8,1,2,3,4,6
int SSUpdateAlign(tagSYMBOL *section, int align)
{
    if (section->kind_4c == 0 || section->kind_4c == 0x12 || section->kind_4c == 0x1f || section->kind_4c == 0x1b || section->kind_4c == 0x20)
        if (!(section->flags_4d & 4) || align > section->align) {
            section->align = align;
            section->flags_4d |= 4;
        }
    return section->align;
}

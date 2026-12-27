// Free functions of the assembly lister.
#include "fleet/list_s050.h"

// @ 0x101cf130 exact
void LiPrintEnd()
{
    void *f = g_103e7f54.value;
    if (f) fclose((FILE *)f);
    f = ListingBufferSpillFile.value;
    if (f) fclose((FILE *)f);
}

// @ 0x101ce530 exact
char *LiAlignToSz(int kind)
{
    switch (kind) {
    case 1: return "BYTE";
    case 2: return "WORD";
    case 4: return "DWORD";
    default: return "PARA";
    }
}

// @ 0x101d0a20 exact
char *MdGetSegName(tagSYMBOL *sym)
{
    char *name = list_segnamestring(sym);
    if (memcmp(name, ".text", 6) == 0)
        return "_TEXT";
    if (name[0] == '.') name++;
    return name;
}

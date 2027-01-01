#include "fesymbol.h"
enum INIT_TYPE { INIT_1A = 0x1a };
#pragma pack(push, 1)
#pragma pack(pop)
tagSYMBOL *CiCreateUnmanagedEntryDataSymbol(tagSYMBOL *sym, INIT_TYPE type);

// Gives a native function that managed code can enter its entry data symbol.
// @ 0x100ee510 exact
void CiEmitNativeToManagedEntryData(tagSYMBOL *sym, tagSYMBOL *entry)
{
    if (sym->flags_3b & 0x8000)
        entry->entryData = CiCreateUnmanagedEntryDataSymbol(sym, INIT_1A);
}

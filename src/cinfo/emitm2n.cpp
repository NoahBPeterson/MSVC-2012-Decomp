// Emits managed-to-native and native-to-managed entry data for a symbol.
#include "fesymbol.h"

int __fastcall is_entrypoint_helper(tagSYMBOL *sym, int flag);
tagSYMBOL *__fastcall CiCreateNativeEntrySymbol(tagSYMBOL *sym, int flag);
void __fastcall CiEmitNativeToManagedEntryData(tagSYMBOL *sym, tagSYMBOL *entry);
void __fastcall CiEmitManagedToManagedEntryData(tagSYMBOL *sym, tagSYMBOL *entry);

// @ 0x100ee190 forced 0,2,3,4,5,1~; frame align pad; conv ?CiCreateNativeEntrySymbol@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1
void __fastcall CiEmitM2NandN2Mentries(tagSYMBOL *sym)
{
    if ((sym->flags & 0x0c) == 0x0c && is_entrypoint_helper(sym, 0))
        return;
    tagSYMBOL *entry = *sym->cinfo;
    if (!entry)
        entry = CiCreateNativeEntrySymbol(sym, 0);
    CiEmitNativeToManagedEntryData(sym, entry);
    CiEmitManagedToManagedEntryData(sym, entry);
}

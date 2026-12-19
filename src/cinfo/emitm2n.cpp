// Emits managed-to-native and native-to-managed entry data for a symbol.
struct tagSYMBOL {
    char pad_00[0x20];
    unsigned long flags; // 0x20
    char pad_24[0x30];
    tagSYMBOL **cinfo;   // 0x54
};

int __fastcall is_entrypoint_helper(tagSYMBOL *sym, int flag);
tagSYMBOL *__fastcall CiCreateNativeEntrySymbol(tagSYMBOL *sym, int flag);
void __fastcall CiEmitNativeToManagedEntryData(tagSYMBOL *sym, tagSYMBOL *entry);
void __fastcall CiEmitManagedToManagedEntryData(tagSYMBOL *sym, tagSYMBOL *entry);

// @ 0x100ee190 open 90% frame: whole body; original reserves a dead push ecx/pop ecx slot, saves edi at entry, drops CiCreateNativeEntrySymbol's dead arg under LTCG, and places is_entrypoint_helper after ret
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

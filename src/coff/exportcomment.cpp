// Emits a COFF export directive comment for a dllexport symbol in the current module.
struct tagMOD;

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_00[0x08];
    tagMOD *mod;         // 0x08
    char pad_0c[0x28];
    unsigned char kind;  // 0x34
    char pad_35[0x06];
    unsigned long flags; // 0x3b
};
#pragma pack(pop)

void __fastcall add_comment(int kind, char *data);
extern __declspec(thread) tagMOD *tls_850;

// @ 0x10118670 forced 0,1,2,3,8,6,7,4,5
void __fastcall coff_export_comment(tagSYMBOL *sym)
{
    if (sym->mod != tls_850)
        return;
    switch (sym->kind) {
    case 1:
        if (sym->flags & 0x200)
            add_comment(0x0c, (char *)sym);
        break;
    case 4:
        if (sym->flags & 0x200)
            add_comment(0x0b, (char *)sym);
        break;
    }
}

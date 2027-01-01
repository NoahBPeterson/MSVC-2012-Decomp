// Emits a COFF export directive comment for a dllexport symbol in the current module.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;

#pragma pack(push, 1)
#pragma pack(pop)

void __fastcall add_comment(int kind, char *data);

// @ 0x10118670 forced 0,1,2,3,8,6,7,4,5
void __fastcall coff_export_comment(tagSYMBOL *sym)
{
    if (sym->mod != tlsContext.module)
        return;
    switch (sym->kind) {
    case 1:
        if (sym->flags_3b & 0x200)
            add_comment(0x0c, (char *)sym);
        break;
    case 4:
        if (sym->flags_3b & 0x200)
            add_comment(0x0b, (char *)sym);
        break;
    }
}

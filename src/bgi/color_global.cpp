// Deciding which global symbols are coloured by the buffer-overflow checker.
#include "fleet/bgi_s029.h"
#include "access.h"

class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

// @ 0x101c8db0 exact
int __fastcall ShouldColorGlobal(tagSYMBOL *sym)
{
    if (sym->field_1c == 0)
        return 0;
    unsigned flags = sym->flags_3b;
    if (flags & 0x400)
        return 0;
    if (sym->flags_20 & 0x400)
        return 0;
    if ((flags & 0x1e0) == 0x40)
        return 0;
    if (!SymbolEmission::DeferSymbolEmission.value) {
        if (!symlook((unsigned)sym->field_28, (tagMOD *)sym->field_8))
            return 0;
    }
    return 1;
}

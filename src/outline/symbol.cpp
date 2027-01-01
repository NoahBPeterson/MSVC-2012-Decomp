// Symbol-table helpers used during outlining.
#include "fesymbol.h"
#include "fleet/tuple_s062.h"


long __fastcall datalloc(tagSYMBOL *sym);

// @ 0x101df1d0 exact
void __fastcall OtlReallocLocals(void *, tagSYMBOL *sym)
{
    if (sym->field_34 == 1 && (sym->field_3f & 0xe) == 2) {
        sym->attributes_20_int &= ~0x800;
        datalloc(sym);
    }
}

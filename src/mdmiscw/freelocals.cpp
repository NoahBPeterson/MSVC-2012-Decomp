// Freeing the local-symbol lists after an emission pass: walk every live
// symbol with the per-symbol free callback, then clear the flag that says
// locals are alive.
#include "context.h"

struct tagSYMBOL;
void __fastcall WvmFreeLocal(tagSYMBOL *);
void __fastcall sub_1005efc0(void *, tagSYMBOL *);
void __fastcall walk_syms_with_context(int, void *, void (__fastcall *)(void *, tagSYMBOL *));

// @ 0x100f1640 exact
void __fastcall WvmFreeLocals()
{
    walk_syms_with_context(1, (void *)WvmFreeLocal, sub_1005efc0);
    tlsContext.temp_base = 0;
}

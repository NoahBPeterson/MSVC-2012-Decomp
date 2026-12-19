// Freeing the local-symbol lists after an emission pass: walk every live
// symbol with the per-symbol free callback, then clear the flag that says
// locals are alive.

struct tagSYMBOL;
void __fastcall WvmFreeLocal(tagSYMBOL *);
void __fastcall sub_1005efc0(void *, tagSYMBOL *);
void __fastcall walk_syms_with_context(int, void *, void (__fastcall *)(void *, tagSYMBOL *));

extern __declspec(thread) int tls_dd14;    // locals-in-scope flag of the thread state

// @ 0x100f1640 exact
void __fastcall WvmFreeLocals()
{
    walk_syms_with_context(1, (void *)WvmFreeLocal, sub_1005efc0);
    tls_dd14 = 0;
}

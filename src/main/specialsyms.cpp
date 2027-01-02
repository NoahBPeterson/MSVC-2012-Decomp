// Creates compiler-synthesized special symbols for the current module.
#include "context.h"
#include "accesscontrolled.h"
struct tagMOD;
struct tagSYMBOL;


// A class, not a struct: the original's mangled ModListHead has V, not U.

extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;

void __fastcall MdmCreateImageBase();
void __fastcall MscCreateGlobalSecurityCookie();
tagSYMBOL *__fastcall libname(char *name, unsigned int a, long b, int c);
void __fastcall MscCreateIsaAvailableSymbol();

// @ 0x1019cca0 forced frame align pad
void __fastcall CreateSpecialSymbols()
{
    tlsContext.module = ModListHead.value;
    MdmCreateImageBase();
    MscCreateGlobalSecurityCookie();
    libname("_fltused", 1, 4, 0);
    MscCreateIsaAvailableSymbol();
}

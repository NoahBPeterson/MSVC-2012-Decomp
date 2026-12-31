// Gives the address of a local variable of the method being read, by number.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagMOD { int field_0; const char *name; };
struct MSILSIG { int field_0; const char *name; char field_8[0x5a]; short nargs; };
struct tagFUNC {
    MSILSIG *sig;
    char field_4[0xcc];
    unsigned nlocals;
    tagSYMBOL **locals;
    tagSYMBOL **args;
};
__declspec(noreturn) void __cdecl fatal_sz(int, ...);
// @ 0x101fd9e0 forced 0,2,3,4,1,5
Tuple *MSILGetLocSym(unsigned index)
{
    if (tlsContext.noConsts)
        return 0;
    tagFUNC *func = tlsContext.tls_dcd0;
    if (func->nlocals <= index)
        fatal_sz(0x160, func->sig->name, tlsContext.module->name);
    return Tuple::MakeUserAddr(func->locals[index]);
}

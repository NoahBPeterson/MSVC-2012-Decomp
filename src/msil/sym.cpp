// MSIL symbol lookup: the address of an argument.
#include "context.h"
struct tagSYMBOL {
    char field_0[4];
    const char *name;
    char field_8[0x5a];
    short argumentCount;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0xd4];
    tagSYMBOL **arguments;
};
struct tagMOD {
    char field_0[4];
    const char *name;
};

class Tuple {
public:
    static Tuple *MakeUserAddr(tagSYMBOL *);
};
__declspec(noreturn) void __cdecl fatal_sz(int, ...);

// @ 0x101fd980 forced 0,2,3,4,1,5; reg _index$1 edi; reg _func$1 ecx; reg t188 esi
Tuple *MSILGetArgSym(unsigned index)
{
    if (tlsContext.noConsts)
        return 0;
    tagFUNC *func = tlsContext.tls_dcd0;
    if ((unsigned)func->symbol->argumentCount <= index)
        fatal_sz(0x160, func->symbol->name, tlsContext.module->name);
    return Tuple::MakeUserAddr(func->arguments[index]);
}

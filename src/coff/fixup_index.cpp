#include "func.h"
#include "context.h"
#include "fesymbol.h"
struct FunctionInfo {
    char field_0[12];
    unsigned long token;
};

int coff_isTokenFixup(unsigned short);

// @ 0x100c4020 forced 0,1,7,2,4,6,3/5
unsigned long coff_fixup_helper(tagSYMBOL *sym, unsigned short type, unsigned char useCurrent)
{
    if (!coff_isTokenFixup(type))
        return sym->index_u;
    if (sym->subclass != 4)
        return sym->token_51;
    if (useCurrent && tlsContext.func->token)
        return tlsContext.func->token;
    return ((FunctionInfo *)sym->info_54)->token;
}

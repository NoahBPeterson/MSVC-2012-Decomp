#include "stacklocals.h"
#include "context.h"

// A local that the stack allocates itself: kind 1, and the storage bits 1 to 3 say 2.
static __forceinline bool IsAutomatic(const tagSYMBOL *sym)
{
    return sym->kind == 1 && (sym->storage_3f & 0xe) == 2;
}

// @ 0x1019d810 forced 0,3,1,2
void PtInlHasBigStackHelper(tagSYMBOL *sym)
{
    if (IsAutomatic(sym))
        tlsContext.tls_11530 += sym->size_u;
}

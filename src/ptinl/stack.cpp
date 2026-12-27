#include "stacklocals.h"
#include "context.h"

// @ 0x1019d810 forced 0,3,1,2
void PtInlHasBigStackHelper(tagSYMBOL *sym)
{
    if (sym->IsAutomatic())
        tlsContext.tls_11530 += sym->size;
}

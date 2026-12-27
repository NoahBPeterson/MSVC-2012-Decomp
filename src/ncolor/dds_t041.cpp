// The scatter-gather list of register/stack copies.
#include "fleet/ncolor_s003.h"
#include "context.h"

struct tagNCOLDDSSYM {
    NCOLDDS header;                                 // the list node
};

struct tagSYM;

// Is sym still named by the scatter-gather list? The list's first word holds the symbol it was built for.
// @ 0x1017b0e0 forced 0,3,4,1,2,6,7,5
int NColDdsStillLegal(tagSYM *sym)
{
    for (NCOLDDS *d = ((NCOLDDS *&)tlsContext.groups); d != &(*(NCOLDDS *)tlsContext.tls_f6bc); d = d->next)
        if ((tagSYM *)d->pending == sym)
            return 1;
    return 0;
}

void NColDdsDeleteListTail(tagNCOLDDSSYM *sym);

// The scatter-gather list of register/stack copies.
#include "fleet/ncolor_s003.h"
#include "context.h"

struct tagNCOLDDSSYM {
    NCOLDDS header;                                 // the list node
};

// @ 0x10221610 exact
void NColDdsDeleteListTail(tagNCOLDDSSYM *sym)
{
    NCOLDDS **link = &((NCOLDDS *&)tlsContext.groups);
    NCOLDDS *d = *link;
    while (d != &(*(NCOLDDS *)tlsContext.tls_f6bc)) {
        if (d == (NCOLDDS *)sym)
            break;
        link = &d->next;
        d = *link;
    }
    *link = &(*(NCOLDDS *)tlsContext.tls_f6bc);
}

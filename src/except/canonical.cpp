#include "seh.h"
#include "try_info.h"
#include "context.h"

struct tagFUNC;
void preprocess_SEH(tagFUNC *);
void process_SEH(tagFUNC *);
tagSEHINFO *current_try();
tagSEHINFO *find_ti(tagSEHINFO *, int);
tagSYM *SehSymLook(sehSymFilterDefTab *, unsigned long);

// @ 0x101a1340 forced order 0 9 < 10 < 11 < 12 < 13 < 14 < 4 < 15 < 17 < 18 < 19 < 20
void canon_SEH(tagFUNC *func)
{
    tlsContext.tls_dbe0 = 0;
    tlsContext.ehDepth = 0;
    tlsContext.tries = 0;
    tlsContext.sehLabel = 0;
    tlsContext.level = -1;
    tlsContext.freeScopes = 0;
    tlsContext.scopes = 0;
    preprocess_SEH(func);
    tlsContext.freeScopes = 0;
    tlsContext.scopes = 0;
    process_SEH(func);
}

// @ 0x101a1840 forced 0,1,2,4,5,7,8/3,6
int SehSymIsFilterDef(tagSYM *sym)
{
    for (tagSEHINFO *info = current_try(); info; info = find_ti(tlsContext.tries, info->field_14))
        if (info->filters && SehSymLook(info->filters, sym->flags_20))
            return 1;
    return 0;
}

// build: /O2 /Zc:wchar_t-
#include "try_info.h"
#include "context.h"

void assert(const unsigned short *, int);

// @ 0x101a20a0 forced 0,1,7/2,3,4,5,6; speed off; prio info first
tagSEHINFO *find_ti(tagSEHINFO *info, int level)
{
    if (level == tlsContext.level)
        return 0;
    for (; info; info = info->next)
        if (info->level == level)
            return info;
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\except.c", 2240);
    return info;
}

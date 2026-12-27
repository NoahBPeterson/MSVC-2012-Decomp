// OpenMP library-helper lookup and call construction.
#include "fleet/omp_s060.h"
#include <intrin.h>
#include "context.h"

#pragma pack(push, 1)
struct tagOMPHELPER {
    const char *field_0;                     // at OmpHelperArray
    const char *name;                        // at g_1001cc8c
    unsigned char pad8;
    unsigned char is_metadata;               // at g_1001cc91
    unsigned char pad[0xe];
};
#pragma pack(pop)
extern const tagOMPHELPER OmpHelperArray[];

struct tagSYMBOL {
    unsigned char pad[0x20];
    unsigned long flags;                     // at +0x20
};

tagSYMBOL *__fastcall libentry(const char *name, int len, unsigned long pool);
void __fastcall OmpGetLibHelperMetadata(tagSYMBOL *sym, OMPHELPER_ENUM helper, unsigned long flags, tagCORSIG *sig);

// @ 0x101d9800 exact
tagSYMBOL *OmpLibHelper(OMPHELPER_ENUM helper, unsigned long flags)
{
    const char *name;
    if (tlsContext.managed)
        name = OmpHelperArray[helper].name;
    else
        name = OmpHelperArray[helper].field_0;
    tagSYMBOL *sym = libentry(name, 0, flags);
    if (tlsContext.managed) {
        if (!(sym->flags & 0x200000) && !OmpHelperArray[helper].is_metadata)
            OmpGetLibHelperMetadata(sym, helper, 0, 0);
        else if (OmpHelperArray[helper].is_metadata)
            sym->flags |= 0x40;
    }
    return sym;
}

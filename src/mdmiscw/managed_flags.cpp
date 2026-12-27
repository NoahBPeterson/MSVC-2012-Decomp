#include "managed.h"
#include "context.h"

// @ 0x10095970 forced 0,4,5,1,2/3; reg t240 edx; reg t241 ecx; reg options eax; reg sym esi; speed off
void WvmInitFuncFlags(tagSYMBOL *sym)
{
    WvmOptions *options = ((WvmOptions *&)tlsContext.module);
    if (options->mode & 2) {
        tlsContext.managed = 1;
        tlsContext.tls_123f8 = 1;
        tlsContext.tls_123fc = 0;
        tlsContext.tls_12404 = 0;
        tlsContext.tls_12408 = 0;
        tlsContext.hasExplicitAlignment = 0;
        tlsContext.tls_12414 = 0;
        tlsContext.tls_12418 = 0;
        tlsContext.tls_12410 = 0;
        if (!(options->mode & 1) && (sym->typeFlags & 0x100000)) {
            tlsContext.managed = 0;
            tlsContext.tls_123f8 = 0;
            tlsContext.tls_123fc = 1;
        }
    } else {
        tlsContext.managed = 0;
        tlsContext.tls_123fc = 0;
    }
}

// @ 0x101aeac0 forced 0,2,4,6,9,11,13,1,3,5,10,12/7,8
int WvmGetUnsupportedMSIL(tagFUNC *func)
{
    int unsupported = 0;
    if (func->flags & 0x800)
        unsupported |= 0x200;
    if (func->flags & 0x40)
        unsupported |= 8;
    if (func->flags2 & 0x8000)
        unsupported |= 0x8000;
    if (!func->symbol->field_9e) {
        unsigned managed = (func->symbol->typeFlags >> 10) & 1;
        __assume(func->symbol != 0);
        if (!managed)
            unsupported |= 0x20;
    }
    if (tlsContext.hasExplicitAlignment)
        unsupported |= 1;
    if (tlsContext.tls_12414)
        unsupported |= 0x20000;
    return unsupported;
}

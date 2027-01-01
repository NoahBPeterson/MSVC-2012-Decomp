// build: ltcg
#include <string.h>
#include "context.h"
#include "fesymbol.h"
enum tagMEMPOOL { DefaultPool = 0 };
enum tagSSR_TYPE { Function = 4, Function14 = 14, Function16 = 16 };
struct tagMOD;
struct FunctionData { char data[29]; };
int ssr_sizeof(tagSSR_TYPE);
tagSYMBOL *newsym(tagSSR_TYPE, tagMEMPOOL);

// The linked kind lookup preserves the pool argument in edx.
__declspec(noinline) tagSSR_TYPE SsrGetKind(tagSYMBOL *sym)
{
    if (sym->kind == Function) {
        if (sym->typeInfo & 0x8000)
            return Function14;
        if (sym->typeInfo & 0x10000)
            return Function16;
    } else if (sym->kind == 1 && (sym->flags_3f & 0x20))
        return (tagSSR_TYPE)2;
    return (tagSSR_TYPE)sym->kind;
}

// @ 0x10116950 forced 0,1,2,4,5,6,7,8,10,13,14,15,3,9,11,12
tagSYMBOL *dupsym(tagSYMBOL *sym, tagMEMPOOL pool)
{
    tagSSR_TYPE kind = SsrGetKind(sym);
    char *data = 0;
    tagSYMBOL *copy = newsym(kind, pool);
    unsigned permanent = copy->permanent;
    if (kind == Function14 || kind == Function || kind == Function16)
        data = copy->data_54;
    memcpy(copy, sym, ssr_sizeof(kind));
    if (copy->key)
        copy->key = 0;
    copy->linked = 0;
    copy->permanent = permanent;
    if (kind == Function14 || kind == Function || kind == Function16)
        copy->data_54 = data;
    if (sym->kind == Function && sym->data_54)
        *(FunctionData *)copy->data_54 = *(FunctionData *)sym->data_54;
    if (!copy->keepUsed)
        copy->used = 0;
    copy->module = tlsContext.module;
    return copy;
}

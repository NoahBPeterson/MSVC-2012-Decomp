// build: ltcg
#include <string.h>
enum tagMEMPOOL { DefaultPool = 0 };
enum tagSSR_TYPE { Function = 4, Function14 = 14, Function16 = 16 };
struct tagMOD;
struct FunctionData { char data[29]; };
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;
    char field_c[0x1c];
    unsigned key;
    char field_2c[8];
    unsigned char kind, field_35;
    unsigned char used : 1;
    unsigned char keepUsed : 1;
    unsigned char field_36 : 2;
    unsigned char linked : 1;
    unsigned char permanent : 1;
    char field_37[4];
    unsigned typeInfo;
    unsigned char flags;
    char field_40[0x14];
    FunctionData *data;
};
#pragma pack(pop)
struct ThreadState { char field_0[0x850]; tagMOD *module; };
__declspec(thread) ThreadState tls_0;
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
    } else if (sym->kind == 1 && (sym->flags & 0x20))
        return (tagSSR_TYPE)2;
    return (tagSSR_TYPE)sym->kind;
}

// @ 0x10116950 forced 0,1,2,4,5,6,7,8,10,13,14,15,3,9,11,12
tagSYMBOL *dupsym(tagSYMBOL *sym, tagMEMPOOL pool)
{
    tagSSR_TYPE kind = SsrGetKind(sym);
    FunctionData *data = 0;
    tagSYMBOL *copy = newsym(kind, pool);
    unsigned permanent = copy->permanent;
    if (kind == Function14 || kind == Function || kind == Function16)
        data = copy->data;
    memcpy(copy, sym, ssr_sizeof(kind));
    if (copy->key)
        copy->key = 0;
    copy->linked = 0;
    copy->permanent = permanent;
    if (kind == Function14 || kind == Function || kind == Function16)
        copy->data = data;
    if (sym->kind == Function && sym->data)
        *copy->data = *sym->data;
    if (!copy->keepUsed)
        copy->used = 0;
    copy->module = tls_0.module;
    return copy;
}

// build: ltcg
#include "fesymbol.h"
#include "bottomup.h"
#include "func.h"
#include "context.h"
struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
#pragma pack(push, 1)
#pragma pack(pop)
struct tagMOD {
    char field_0[0x396];
    unsigned char flags;
};
// The linked caller keeps the function pointer in ECX across this test.
__declspec(noinline) int GSBufferCandidate(tagFUNC *func, tagSYMBOL *sym)
{
    if ((func->symbol->flags & 0x10000000) || !(sym->flags & 0x4000000))
        return 0;
    return (func->flags & 8) || sym->size > 4;
}
void GSMakeArrayPad(tagFUNC *);

// @ 0x1016e8d0 forced 0,1,2,3,4,13,5,6,7,8,9,10,11,12; shrinkwrap off; reg entry eax
void GSMakeArrayPadIfNeeded(tagFUNC *func, tagSYMBOL *sym)
{
    if (sym->kind != 1)
        return;
    switch ((sym->storage_3f >> 1) & 7) {
    case 1:
    case 3:
        break;
    default:
        return;
    }
    if (!(tlsContext.module->flags & 1) || func->cookie)
        return;
    if (!(tlsContext.tls_dcd0->flags & 0x80000)) {
        tagSYMBOL *entry = tlsContext.tls_dcd0->symbol;
        if (entry->flags & 0x80)
            return;
        if (entry->kind == 4 && (entry->attributes & 0x8000)) {
            tagCALLGRAPHNODE *info = entry->node;
            if (info->bottomUp.get_ipIsNoReturn())
                return;
        }
    }
    if (!(tlsContext.tls_dcd0->symbol->flags & 0x400) && GSBufferCandidate(func, sym))
        GSMakeArrayPad(func);
}

// Gives the native entry symbol that stands for a managed function's formal, creating it on first use.
#include "fesymbol.h"
#include "context.h"
struct tagCILMETASCOPE {
    int field_0;
};
struct tagCALLGRAPHNODE {
    int field_0;
    struct tagSYMBOL *sym;          // 0x04
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;          // 0x2f4
    char field_2f8[0xa0];
    unsigned char field_398;        // 0x398
};
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
int is_entrypoint_helper(tagSYMBOL *, int);
tagSYMBOL *CiCreateNativeEntrySymbol(tagSYMBOL *, int);
void CiEmitManagedToNativeEntryAddrData(tagSYMBOL *, tagSYMBOL *);
void CgMarkInstantiateAndPropagate(tagSYMBOL *, int);
// @ 0x100f19b0 forced 0,2,3,5,6,8,9,10,11,12,13,14,7,1/4; conv ?CiCreateNativeEntrySymbol@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1; conv ?CiEmitManagedToNativeEntryAddrData@@YIXPAUtagSYMBOL@@0@Z dead=1; frame align pad; reg t224 edx
tagSYMBOL *CiGetFormalDescrSym(tagSYMBOL *sym, int)
{
    if (!(sym->mod->field_398 & 2))
        return sym;
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->module->field_398 & 1)
        return sym;
    if ((sym->flags & 0xc) == 0xc && is_entrypoint_helper(sym, 0))
        return sym;
    if (sym->bits & 0x120000)
        return sym;
    if (!sym->field_54[0])
        CiCreateNativeEntrySymbol(sym, 0);
    if (!sym->field_54[1])
        CiEmitManagedToNativeEntryAddrData(sym, 0);
    if ((sym->bits & 0x8000) && !(sym->bits & 0x400)) {
        CgMarkInstantiateAndPropagate(sym, 0);
        CgMarkInstantiateAndPropagate(sym->field_54[0], 0);
    }
    return sym->field_54[0];
}

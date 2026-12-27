#include "invasion.h"

struct tagSBVNEXTPOS { int fields[3]; };
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
void ECGGetInvadingTypesFromEntryPoint(tagSYMBOL *, tagBV *);
void ECGInvasionAnalysisProcessGlobals();
int EntryFilterFunction(tagSYMBOL *, tagRICHTYPE *);
void ECGGetVirtualMemberFunctions(tagBV *, tagBV *, int (*)(tagSYMBOL *, tagRICHTYPE *));
tagSYMBOL *ModL2SymLook(unsigned long);
void ECGAddExternalOutParameter(tagSYMBOL *, int, tagCALLGRAPHNODE *, unsigned short);

// @ 0x10052e00 forced 0,5,1,2,4,6,3; frame align pad
void ECGGetInvadingTypesFromEntryPoints(tagBV *symbols, tagBV *types)
{
    tagSBVNEXTPOS pos;
    for (unsigned long i; (i = SbvNextEx(symbols, &pos)) != -1; symbols = 0) {
        tagSYMBOL *symbol = TypeSystem::builder.value->LookUpSymbol(i);
        ECGGetInvadingTypesFromEntryPoint(symbol, types);
        if (symbol->node && symbol->node->types->invading)
            SbvOr(types, symbol->node->types->invading);
    }
}

// @ 0x101a0b90 forced 0,5,1,2,4,3,6
void ECGInvasionAnalysisPartOne()
{
    ECGInvasionAnalysisProcessGlobals();
    SbvOr(g_103e72a0.value, g_103e72a4.value);
    for (tagCALLGRAPHNODE *node = CGnodes.value; node; node = node->next) {
        if ((node->flags_fc & 0xc) && node->types->invading)
            SbvOr(g_103e7290.value, node->types->invading);
    }
    ECGGetInvadingTypesFromEntryPoints(g_103e72a0.value, g_103e7290.value);
}

// @ 0x1013a7e0 forced 0,5,1,2,3,4,6
void ECGGetEntryPointsFromEscapingTypes(tagBV *types, tagBV *entries)
{
    ECGGetVirtualMemberFunctions(g_103e7294.value, entries, EntryFilterFunction);
    tagSBVNEXTPOS pos;
    for (unsigned long i = SbvNextEx(g_103e72a4.value, &pos); i != -1; i = SbvNextEx(0, &pos)) {
        tagRICHTYPE *type = TypeSystem::builder.value->LookUpSymbol(i)->type;
        if (type && SbvTestBit(types, type->id))
            SbvSetBit(entries, i);
    }
}

// @ 0x101a0e20 forced 0,4,1,3,5,6,7,8,10,11,9~,2; counts entry=1000 bi@5.0=0:0:0 bi@21.0=0:0:0 fill; speed off; reg i ecx
void ECGInitializeExternalOutParameters(tagBV *symbols)
{
    tagSBVNEXTPOS pos;
    for (;; symbols = 0) {
        unsigned long i = SbvNextEx(symbols, &pos);
        if (i == -1)
            break;
        tagSYMBOL *symbol = ModL2SymLook(i);
        if (!symbol->type)
            continue;
        Signature *sig = symbol->type->signature;
        int index = 0;
        Parameter *param = sig->parameters;
        if (sig->field_d == 1)
            param = param->next;
        for (; param; param = param->next) {
            ++index;
            if ((param->kind > 3 || param->kind < 2) && TypeSystem::IsPointerToPointerToVoid(param->type))
                ECGAddExternalOutParameter(symbol, index, 0, 0);
        }
    }
}

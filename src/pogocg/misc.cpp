// Miscellaneous pogocg functions.
#include "pogocg.h"
#include "context.h"

// @ 0x10207f20 exact
void __fastcall PogoCgAddImportEntries()
{
    tagSYMBOL *sym = g_103fa218.value;
    if (sym) {
        for (; sym->field_80; sym = sym->field_80)
            ;
        sym->field_80 = Eentry_list.value;
        Eentry_list.value->field_84 = &sym->field_80;
        sym->field_84 = (tagSYMBOL **)&Eentry_list;
        Eentry_list.value = g_103fa218.value;
    }
}

// @ 0x10209900 exact
void __fastcall PogoCgPrePassNoLTCG(tagSYMBOL *sym)
{
    tlsContext.funcSymbol = sym;
    if (sym->flags_ae & 0x800)
        return;
    void *p = (void *)sym->mod;
    ((void *&)tlsContext.module) = p;
    tlsContext.moduleName = *(void **)((char *)p + 4);
    startproc(sym);
    PogoFunctionInit(tlsContext.funcSymbol);
    dop2_GetInitialTuples();
    PogoCgPrePass(1);
    if (PogoMasterFlag.value == 2)
        PogoDbCloseFunction();
    *(unsigned *)((char *)((void *&)tlsContext.module) + 0x18) = 0;
    *(unsigned *)((char *)((void *&)tlsContext.module) + 0x1c) = 0;
    endproc();
    tlsContext.funcSymbol = 0;
}

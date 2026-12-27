#include "emission.h"
#include "context.h"

extern "C" __declspec(dllimport) int __cdecl strncmp(const char *, const char *, unsigned);
void data_cache_opt(tagSYMLIST *);
void LiListSymbols();
void BGICreateInitSections();
tagSYMLIST *MscAllocateSegments(tagSYMLIST *);
void obj_initsyms(tagSYMLIST *);
void LiPrintInitSyms(tagSYMLIST *);
void EmitResetEmitLists();

// @ 0x100f5280 forced 0,1,4,5,3,7,8,6,2~
void SymbolEmission::AppendToModuleEmitList(tagSYMBOL *sym, tagMOD *module)
{
    tagSYMLIST *entry = (tagSYMLIST *)getmem(40, sizeof(tagSYMLIST));
    entry->next = 0;
    entry->symbol = sym;
    if (sym->name && !strncmp(sym->name, "__@@_PchSym_", 12)) {
        entry->next = module->emitHead;
        module->emitHead = entry;
        if (!module->emitTail)
            module->emitTail = entry;
    } else {
        if (module->emitTail)
            module->emitTail->next = entry;
        else
            module->emitHead = entry;
        module->emitTail = entry;
    }
}

// @ 0x100f2c10 forced 0,1,2,5,3,4,6,7,8
void SymbolEmission::EmitAllSegments()
{
    tagMOD *saved = tlsContext.module;
    for (tlsContext.module = ModListHead.value; tlsContext.module; tlsContext.module = tlsContext.module->next) {
        ((unsigned &)tlsContext.moduleName) = tlsContext.module->id;
        tagSYMLIST *entry = tlsContext.module->emitHead;
        while (entry && entry->symbol->kind == 9) {
            pob_outputsymbol.value(entry->symbol);
            entry = entry->next;
        }
        tlsContext.module->emitHead = entry;
    }
    tlsContext.module = saved;
}

// Two returns keep the shift and mask as values (docs/codegen.md, "A kind test").
static __forceinline int IsExternal(tagSYMBOL *sym)
{
    int external = (sym->flags_3b >> 15) & 1;
    if (!external)
        return 0;
    return external;
}

static __forceinline unsigned char IsEmitted(tagSYMBOL *sym)
{
    unsigned char emitted = (sym->flags_36 >> 1) & 1;
    if (!emitted)
        return 0;
    return emitted;
}

// @ 0x10121a10 forced 0,10,1,5,8,9,6,7~,11,2,3,4~
void SymbolEmission::EmitSymbolList(tagSYMLIST *list)
{
    data_cache_opt(list);
    for (; list; list = list->next) {
        tagSYMBOL *sym = list->symbol;
        if (!DeferSymbolEmission.value && sym->kind == 4) {
            unsigned storage = (sym->flags_3b >> 5) & 15;
            if (storage == 5 || storage == 3)
                continue;
        }
        if (sym->kind == 4 && IsExternal(sym) && IsEmitted(sym))
            continue;
        pob_outputsymbol.value(sym);
    }
    LiListSymbols();
}

// @ 0x100f4340 forced 0,2,3,4,1; shrinkwrap off; order 2 2 < 3 < 4
void SymbolEmission::EmitSymbols()
{
    if (BGIEnabled.value)
        BGICreateInitSections();
    tagMOD *saved = tlsContext.module;
    tagSYMLIST *list = MscAllocateSegments(AllocInitSymbols(ProcessModuleLists()));
    obj_startcode.value();
    for (tlsContext.module = ModListHead.value; tlsContext.module; tlsContext.module = tlsContext.module->next) {
        ((unsigned &)tlsContext.moduleName) = tlsContext.module->id;
        EmitSymbolList(tlsContext.module->emitHead);
    }
    tlsContext.module = saved;
    obj_initsyms(list);
    LiPrintInitSyms(list);
    obj_stopcode.value();
    EmitResetEmitLists();
}

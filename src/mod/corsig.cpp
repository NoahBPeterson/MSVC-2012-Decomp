// The table of CLR signatures attached to a module.
#include "mod.h"

// Look up the signature of `sym` in `mod`, and return one of its two values.
// @ 0x101d76d0 exact
tagCORSIG *ModGetCorSigInTable(tagSYMBOL *sym, int insert, tagMOD *mod)
{
    tagCORSIG **table = mod->corSigTable;
    if (!table)
        return 0;
    int signature = sym->index_28_int;
    tagCORSIG *cs;
    for (cs = table[signature & 0x7f]; cs; cs = cs->next) {
        if (signature == cs->signatureIndex)
            break;
    }
    if (!cs)
        return 0;
    return insert ? cs->field_c : cs->field_8;
}

// Register the CLR signature of `sym` with its module.
// @ 0x101d7130 exact
void ModAddCorSig(tagSYMBOL *sym)
{
    if (sym->kind == 1) {
        if (sym->flags3f & 0x20)
            ModAddCorSigToMod(sym, sym->signature, sym->secondSignature, sym->module);
        else
            ModAddCorSigToMod(sym, sym->signature, 0, sym->module);
    } else if (sym->kind == 4) {
        ModAddCorSigToMod(sym, ((tagCORSIG *)sym->field_54_int)->field_8, 0, sym->module);
    }
}

// Add the signature of `sym` to the table kept in `mod`.
// @ 0x101d7160 forced reg t191 eax; reg t192 ecx; reg t193 ecx; reg t194 ecx
void ModAddCorSigToMod(tagSYMBOL *sym, tagCORSIG *cs, tagCORSIG *cs2, tagMOD *mod)
{
    if (!(sym->flags & 0x2000000))
        return;
    if (!mod->corSigTable)
        mod->corSigTable = (tagCORSIG **)getmem(4, 0x200);
    if (ModGetCorSigInTable(sym, 0, mod))
        return;
    int index = sym->index_28_int & 0x7f;
    tagCORSIG *node;
    if (sym->kind == 1 && (sym->flags3f & 0x20)) {
        node = (tagCORSIG *)getmem(4, 0x10);
        node->field_8 = cs;
        node->field_c = cs2;
    } else {
        node = (tagCORSIG *)getmem(4, 0xc);
        node->field_8 = cs;
    }
    node->signatureIndex = sym->index_28_int;
    node->next = mod->corSigTable[index];
    mod->corSigTable[index] = node;
}

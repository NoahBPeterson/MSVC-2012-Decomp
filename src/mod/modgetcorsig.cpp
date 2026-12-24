#include "mod.h"

struct tagCILMETASCOPE;
tagCORSIG *IMetaCopyCorSigToScope(tagCILMETASCOPE *from, tagCILMETASCOPE *to, tagCORSIG *sig, int);

// The metadata scope inside a module.
static __forceinline tagCILMETASCOPE *ScopeOf(tagMOD *mod)
{
    return (tagCILMETASCOPE *)&mod->field_2ac[0x2f4 - 0x2ac];
}

// The CLR signature of `sym`, valid in the current module's metadata scope.
// @ 0x100efbc0 open
tagCORSIG *ModGetCorSig(tagSYMBOL *sym, int insert)
{
    tagCORSIG *cs;
    if (!(sym->flags & 0x2000000))
        return 0;
    if (sym->kind == 1) {
        if (insert)
            cs = (tagCORSIG *)sym->field_6c;
        else
            cs = sym->managed.split.managedSignature;
    } else {
        cs = sym->managed.corSigPtr54->field_8;
    }
    tagMOD *mod = tls_850;
    if (mod == sym->module)
        return cs;
    if (sym->kind == 1) {
        unsigned char linkage = (sym->flags3f >> 1) & 7;
        if (linkage == 1 || linkage == 3)
            return cs;
    }
    tagCORSIG *found = ModGetCorSigInTable(sym, insert, mod);
    if (found)
        return found;
    tagMOD *owner = sym->module;
    return IMetaCopyCorSigToScope(ScopeOf(owner), ScopeOf(mod), cs, 4);
}

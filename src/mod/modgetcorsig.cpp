// The CLR signature of a symbol, for use in the module being compiled.
#include "mod.h"
#include "context.h"

struct tagCILMETASCOPE;
tagCORSIG *IMetaCopyCorSigToScope(tagCILMETASCOPE *from, tagCILMETASCOPE *to, tagCORSIG *sig, int);

// The metadata scope inside a module (+0x2f4). The assertion, and `owner` in a local below, keep
// `lea ecx, [ecx + 0x2f4]` instead of `add ecx, 0x2f4`.
static __forceinline tagCILMETASCOPE *ScopeOf(tagMOD *mod)
{
    tagCILMETASCOPE *scope = (tagCILMETASCOPE *)&mod->field_2ac[0x2f4 - 0x2ac];
    __assume(scope != 0);
    return scope;
}

// The CLR signature of `sym`, copied into the current module's metadata scope when it comes from another module.
// @ 0x100efbc0 forced 0,2,3,5,7,8,14,6,1,4/9,10,11,12,13; shrinkwrap off; prio mod first; reg mod ebx; reg insert ebx; reg t236 eax; reg t237 eax; order 7 5 < 2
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
    tagMOD *mod = tlsContext.module;
    if (mod == sym->module)
        return cs;
    if (sym->kind == 1) {
        unsigned char storage = (sym->flags3f >> 1) & 7;
        if (storage == 1 || storage == 3)
            return cs;
    }
    tagCORSIG *found = ModGetCorSigInTable(sym, insert, mod);
    if (found)
        return found;
    tagMOD *owner = sym->module;
    return IMetaCopyCorSigToScope(ScopeOf(owner), ScopeOf(mod), cs, 4);
}

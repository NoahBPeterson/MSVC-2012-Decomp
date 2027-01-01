#include "module.h"
struct tagOOHASH;
struct tagOONODE {
    char field_0[0x34];
    unsigned flags;
};
int IMetaIsStaticField(tagCILMETASCOPE *, unsigned);
unsigned IMetaGetClassFromMember(tagCILMETASCOPE *, unsigned);
tagOONODE *ooFindType(tagOOHASH *, unsigned);

// @ 0x1013c360 forced 0,1,5,6,2,3,4
int WvmIsStaticWithSideEffects(tagMOD *mod, unsigned token)
{
    tagCILMETASCOPE *scope = &mod->scope;
    unsigned kind = token & 0xff000000;
    if ((kind == 0x04000000 || kind == 0x0a000000) && IMetaIsStaticField(scope, token)) {
        unsigned type = IMetaGetClassFromMember(scope, token);
        if (type & 0xffffff)
            return ooFindType(mod->types, type)->flags & 1;
    }
    return 0;
}

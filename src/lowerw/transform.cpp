// Promotion of a structure temporary to a variable with a signature of its own (lowerw.obj).
#include "context.h"
struct tagCORSIG;
struct tagCILMETASCOPE;
struct tagSYMBOL;
class Tuple;

struct tagMOD {
    char field_0[0x2f4];
    char metaScope[1];                      // a tagCILMETASCOPE
};

struct tagSYM {
    unsigned type;                          // bits 0..11: the size
    tagSYMBOL *symbol;
    unsigned char storage;
    char field_9[3];
    tagSYM *base;
    char field_10[8];
    Tuple *definition;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
    char field_24[0x31];
    tagCORSIG *signature;                   // +0x55
};
#pragma pack(pop)

class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;
    char field_d[0x17];
    tagSYM *sym;
};

char *getmem(unsigned pool, unsigned size);
void SymPromoteTmpvar(tagSYM *, int);
void IMetaCreateUniqStruct(tagCILMETASCOPE *, tagCORSIG *, int, unsigned size);

// @ 0x101f3f00 forced conv ?IMetaCreateUniqStruct@@YIXPAUtagCILMETASCOPE@@PAUtagCORSIG@@HI@Z dead=2; reg _symbol$1 edi
void WvmPromoteStructTemp(Tuple *t, tagCORSIG *sig)
{
    if (((1 << t->kind) & 6) && t->sym->storage == 3 && !t->sym->definition)
        SymPromoteTmpvar(t->sym, 1);
    tagSYM *base = t->sym->base;
    tagSYMBOL *symbol = base->symbol;
    unsigned type = base->type;
    if (!(symbol->flags & 0x2000000) || !symbol->signature) {
        if (!sig) {
            sig = (tagCORSIG *)getmem(0, 9);
            IMetaCreateUniqStruct((tagCILMETASCOPE *)tlsContext.module->metaScope, sig, 0, type & 0xfff);
        }
        symbol->flags |= 0x2000000;
        symbol->signature = sig;
    }
}

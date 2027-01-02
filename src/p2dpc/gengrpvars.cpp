#include "sympool.h"
#include "besymtab.h"
#include "context.h"
#include "symbol.h"
struct SymInfo {
    unsigned field_0;
    unsigned char *name;
};
int sub_102348a0(tagSYM *);
int IsDPDebugInfoGenerationEnabled();
class GroupSharedSymMap {
public:
    void AddGroupSharedVarMapping(unsigned char *, tagSYM *);
};
class DPCCodeEmitter {
    virtual void slot0();
    virtual void GenGroupVarStorageClass();
    char pad[0xfc];
    GroupSharedSymMap *mapping;
protected:
    void GenDeclFromBaseSym(tagSYM *);
    void GenGroupVarsDecl();
};

// @ 0x102303e0 forced 0,3,5,8,9,10,11,6,4,7,1,2; frame align on; counts entry=1000 fill; speed off
void DPCCodeEmitter::GenGroupVarsDecl()
{
    for (tagSYMPOOL *n = tlsContext.symtab->pools; n; n = n->next) {
        for (tagSYM *s = n->symbols; s < n->free; ++s) {
            if (s->kind == 0x10 || s != s->base || !sub_102348a0(s))
                continue;
            GenGroupVarStorageClass();
            GenDeclFromBaseSym(s);
            if (IsDPDebugInfoGenerationEnabled())
                mapping->AddGroupSharedVarMapping(((SymInfo *)s->info_4)->name, s);
        }
    }
}

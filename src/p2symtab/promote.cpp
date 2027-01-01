#include "fesymbol.h"
#include "func.h"
#include "context.h"
struct tagSYMTAB;
struct KeyList {
    unsigned long key;
    int field_4;
    KeyList *next;
};
class ValidateNoWorkerWrite {};
template<class T, class Policy> class AccessControlled { public: T value; };
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};
enum tagMEMPOOL { SymbolPool = 4 };
enum PutSymFlags { DefaultFlags = 0 };
extern tagSYMTAB Symtab0;
tagSYMBOL *dupsym(tagSYMBOL *, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
char *pstrdup(const char *, tagMEMPOOL);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
int to_be_emitted(tagSYMBOL *);

// @ 0x10115ab0 forced 0,2,3,4,5,7,8,9,10,11,6,1; shrinkwrap off
tagSYMBOL *SsrPromote(tagSYMBOL *sym, tagFUNC *func)
{
    if (!SymbolEmission::DeferSymbolEmission.value)
        return sym;
    if (sym->owner_symbol)
        return sym->owner_symbol;
    sym->field_10_u = 0;
    tagSYMBOL *copy = dupsym(sym, SymbolPool);
    SSSetKey(copy, newkey());
    if (sym->name)
        copy->name = pstrdup(sym->name, SymbolPool);
    copy->owner_symbol = func->symbol;
    if (!copy->id_43) {
        CContext *state = &tlsContext;
        unsigned id = ((unsigned &)state->labelNumber);
        ((unsigned &)state->labelNumber) = id + 1;
        copy->id_43 = id;
    }
    putsym(&Symtab0, copy, DefaultFlags);
    for (KeyList *p = (KeyList *)copy->field_4e; p; p = p->next)
        p->key = copy->key;
    sym->owner_symbol = copy;
    to_be_emitted(copy);
    return copy;
}

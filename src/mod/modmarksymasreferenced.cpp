// Marks a symbol as referenced and queues it for emission, following a managed reference to its definition.
#include "module.h"
#include "context.h"
#include "fesymbol.h"
struct tagGLOBALREF { tagSYMBOL *definition; };
struct tagSSRMAP;
struct tagPCHFILELIST;
int to_be_emitted(tagSYMBOL *, int);
int SSMarkIsInstantiate(tagSYMBOL *);
void ModMarkExtEntryReferenced(tagSYMBOL *, int);
void ModMarkWeakEntryReferenced(tagSYMBOL *, int);
struct tagSYMKEYLIST;
struct tagSYMLISTOFKEYS {
    tagSYMLISTOFKEYS *next;
    tagSYMKEYLIST *keys;
    tagSYMBOL *sym;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerAccess;
extern AccessControlled<tagSYMLISTOFKEYS *, ValidateNoWorkerAccess> InitRefList;
void ModMarkSymKeyListAsReferenced(tagSYMKEYLIST *);
// @ 0x10116340 forced 0,1,4,13,14,15,17,18,32,33,19,20,21,22,23,26,27,24,25,28,29,30,5,7,8,2,3,31,6/9,10,11,12,16; frame align on; reg t293 edi
int ModMarkSymAsReferenced(tagSYMBOL *sym, int)
{
    unsigned char kind = sym->kind;
    if (kind == 4) {
        int result = 0;
        unsigned info = sym->typeInfo;
        if ((info & 0x10000) && !(sym->flags36 & 1)) {
            ModMarkWeakEntryReferenced(sym, 1);
            result = 1;
        } else if ((info & 0x1e0) == 0x80) {
            tagSYMBOL *def = sym->field_54 ? ((tagGLOBALREF *)sym->field_54)->definition : 0;
            to_be_emitted(sym, sym->flags36 >> 5 & 1);
            result = 1;
            if (def && (def->typeInfo & 0x8000) && !(def->typeInfo & 0x20000) && (sym->typeInfo & 0x80000))
                sym = def;
        }
        if ((sym->typeInfo & 0x8000) && !(sym->flags5c & 0x20)) {
            to_be_emitted(sym, sym->flags36 >> 5 & 1);
            if (!(sym->typeInfo & 0x400) || (sym->typeInfo & 0x800))
                SSMarkIsInstantiate(sym);
            ModMarkExtEntryReferenced(sym, 0);
            return 1;
        }
        return result;
    }
    if (kind == 1) {
        if ((sym->flags & 0x20) && !(sym->flags & 0x40)) {
            sym->flags |= 0x40;
            if (sym->flags & 0x80)
                for (tagSYMLISTOFKEYS *l = InitRefList.value; l; l = l->next)
                    if (l->sym == sym) {
                        ModMarkSymKeyListAsReferenced(l->keys);
                        break;
                    }
        } else {
            if ((sym->typeInfo & 0x1e0) != 0x40)
                return 0;
            to_be_emitted(sym, sym->flags36 >> 5 & 1);
        }
    }
    return 1;
}

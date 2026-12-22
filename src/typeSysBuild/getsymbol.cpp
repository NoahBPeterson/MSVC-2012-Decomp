// build: /Oi
// Finds a symbol by name, first among the module-level names and then among the builder's own.
#include <string.h>
struct tagSYMBOL {
    tagSYMBOL *next;
    char *name;
};
struct tagHASHBUCKET {
    tagHASHBUCKET *next;
    unsigned long hash;
    tagSYMBOL *symbol;
};
struct tagL2NAMESYMTAB {
    tagHASHBUCKET *buckets[1];
};
extern tagL2NAMESYMTAB L2NameSymtab;
unsigned long ModHashName(const char *name);
namespace TypeSystem {
class Builder {
    struct NameEntry {
        tagSYMBOL *symbol;
        unsigned long hash;
        NameEntry *next;
    };
    char field_0[0x10];
    tagSYMBOL **byNumber;
    NameEntry **byName;
public:
    tagSYMBOL *GetSymbol(const char *name);
};
// @ 0x10117c70 forced 0,12,13,15,16,28,17,27,18,19,20,21,22,23,25,14,30,1,2,3,4,5,6,7,9,10,11,29,24,8,26
tagSYMBOL *Builder::GetSymbol(const char *name)
{
    unsigned long hash = ModHashName(name);
    unsigned long folded = (hash >> 16) ^ hash;
    for (tagHASHBUCKET *b = L2NameSymtab.buckets[folded % 0x33d91]; b; b = b->next) {
        if (b->hash == hash) {
            tagSYMBOL *sym = b->symbol;
            if (!strcmp(sym->name, name))
                return sym;
        }
    }
    if (byName) {
        for (NameEntry *e = byName[folded % 0x1525]; e; e = e->next) {
            if (e->hash == hash) {
                tagSYMBOL *sym = e->symbol;
                if (!strcmp(sym->name, name))
                    return sym;
            }
        }
    }
    return 0;
}
}
